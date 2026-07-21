#!/usr/bin/env bash
set -euo pipefail

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repository_root=$(CDPATH= cd -- "$script_dir/.." && pwd)
handoff_root="$repository_root/docs/research-inputs/orthad-implementation-handoff"
v22_root="$handoff_root/source_packages/p5-b3-v22_orthad-deep-execution_20260717T175655Z"
reference_root="$handoff_root/reference_outputs"
temporary_root=$(mktemp -d "${TMPDIR:-/tmp}/orthad-oi6.XXXXXXXX")
trap 'rm -rf -- "$temporary_root"' EXIT

rustc --edition=2021 -C opt-level=3 -C overflow-checks=yes -D warnings \
    "$script_dir/oi6_compact_deep_validator.rs" \
    -o "$temporary_root/oi6_compact_deep_validator"

"$temporary_root/oi6_compact_deep_validator" \
    1000000000 \
    "$temporary_root/L_CHECKPOINTS_rust.csv" \
    "$temporary_root/DEEP_RUN_1B_rust.json" \
    2>"$temporary_root/DEEP_RUN_1B_rust_PERFORMANCE.json"

"${CC:-cc}" -O3 -std=c11 -Wall -Wextra -Werror \
    "$v22_root/native/orthad_deep_runner.c" \
    -o "$temporary_root/orthad_deep_runner"

"$temporary_root/orthad_deep_runner" \
    1000000000 \
    "$temporary_root/L_CHECKPOINTS_c.csv" \
    >"$temporary_root/DEEP_RUN_1B_c.json" \
    2>"$temporary_root/DEEP_RUN_1B_c_PERFORMANCE.json"

cmp "$temporary_root/L_CHECKPOINTS_rust.csv" \
    "$reference_root/L_CHECKPOINTS_gcc.csv"
cmp "$temporary_root/L_CHECKPOINTS_c.csv" \
    "$reference_root/L_CHECKPOINTS_gcc.csv"
cmp "$temporary_root/DEEP_RUN_1B_rust.json" \
    "$reference_root/DEEP_RUN_1B_gcc.json"

normalize_json() {
    sed -e '/^[[:space:]]*{[[:space:]]*$/d' \
        -e '/^[[:space:]]*}[[:space:]]*$/d' \
        -e 's/^[[:space:]]*//' \
        -e 's/:[[:space:]]*/:/' \
        -e 's/,[[:space:]]*$//' "$1" | LC_ALL=C sort
}

normalize_json "$temporary_root/DEEP_RUN_1B_c.json" \
    >"$temporary_root/DEEP_RUN_1B_c.normalized"
normalize_json "$reference_root/DEEP_RUN_1B_gcc.json" \
    >"$temporary_root/DEEP_RUN_1B_reference.normalized"
cmp "$temporary_root/DEEP_RUN_1B_c.normalized" \
    "$temporary_root/DEEP_RUN_1B_reference.normalized"

rust_csv_sha=$(sha256sum "$temporary_root/L_CHECKPOINTS_rust.csv" | cut -d' ' -f1)
rust_json_sha=$(sha256sum "$temporary_root/DEEP_RUN_1B_rust.json" | cut -d' ' -f1)

printf '%s\n' \
    "OI-6 deep release validation: PASS" \
    "ticks: 1000000000" \
    "completed L checkpoints: 26" \
    "independent Rust CSV SHA-256: $rust_csv_sha" \
    "independent Rust JSON SHA-256: $rust_json_sha" \
    "Rust performance: $(tr -d '\n' <"$temporary_root/DEEP_RUN_1B_rust_PERFORMANCE.json")" \
    "fresh C performance: $(tr -d '\n' <"$temporary_root/DEEP_RUN_1B_c_PERFORMANCE.json")"
