#!/usr/bin/env bash
set -euo pipefail
snapshot="/tmp/qbl-cp12-cell.snap"
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-cell-cli -- save 500 "$snapshot"
cargo run -p phase-cell-cli -- inspect "$snapshot"
cargo run -p phase-cell-cli -- resume "$snapshot" 20
cargo run -p phase-cell-cli -- independent
make benchmark
rm -f "$snapshot"
