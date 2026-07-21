#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
python "$ROOT/source/native_emergence_search.py"
python -m unittest discover -s "$ROOT/tests" -p 'test_*.py' -v
