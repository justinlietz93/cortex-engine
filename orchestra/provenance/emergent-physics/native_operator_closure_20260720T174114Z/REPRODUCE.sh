#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
export OPENBLAS_NUM_THREADS=1
export OMP_NUM_THREADS=1
export MKL_NUM_THREADS=1
python "$ROOT/source/native_operator_closure.py" 2>&1 | tee "$ROOT/evidence/local_run.txt"
python "$ROOT/source/symbolic_audit.py" 2>&1 | tee "$ROOT/evidence/symbolic_run.txt"
python -m pytest -q "$ROOT/tests" 2>&1 | tee "$ROOT/evidence/test_run.txt"
echo "native operator closure reproduction: PASS"
