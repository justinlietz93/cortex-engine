#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$ROOT/evidence/rebuild"
rm -rf "$BUILD"; mkdir -p "$BUILD"
clang -std=c11 -O3 -Wall -Wextra -Werror -pedantic -I"$ROOT/engine_kernel" -c "$ROOT/engine_kernel/qbl_step_wide_v0.S" -o "$BUILD/qbl_step_wide_v0.o"
clang -std=c11 -O3 -Wall -Wextra -Werror -pedantic -I"$ROOT/engine_kernel" "$ROOT/source/autonomous_engine_observer.c" "$BUILD/qbl_step_wide_v0.o" -lm -o "$BUILD/autonomous_engine_observer"
(cd "$BUILD" && ./autonomous_engine_observer 5)
python "$ROOT/source/validate_observatory.py"
python -m unittest discover -s "$ROOT/tests" -v
