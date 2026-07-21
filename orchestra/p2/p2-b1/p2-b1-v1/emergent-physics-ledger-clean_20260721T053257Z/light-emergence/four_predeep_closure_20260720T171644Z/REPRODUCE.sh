#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
export PYTHONDONTWRITEBYTECODE=1
python3 -B "$ROOT/source/four_predeep_closure.py" 2>&1 | tee "$ROOT/evidence/local_run.txt"
python3 -B -m unittest discover -s "$ROOT/tests" -p 'test_*.py' -v 2>&1 | tee "$ROOT/evidence/test_run.txt"
