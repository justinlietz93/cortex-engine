#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
python "$ROOT/source/native_first_generation_closure.py" 2>&1 | tee "$ROOT/evidence/reproduce_source.txt"
python "$ROOT/source/symbolic_audit.py" 2>&1 | tee "$ROOT/evidence/reproduce_symbolic_audit.txt"
pytest -q "$ROOT/tests" 2>&1 | tee "$ROOT/evidence/reproduce_tests.txt"
python "$ROOT/source/build_notebook.py"
python "$ROOT/source/execute_notebook.py" 2>&1 | tee "$ROOT/evidence/reproduce_notebook.txt"
(
  cd "$ROOT"
  sha256sum -c MANIFEST_SHA256.txt
) 2>&1 | tee "$ROOT/evidence/reproduce_manifest_check.txt"
