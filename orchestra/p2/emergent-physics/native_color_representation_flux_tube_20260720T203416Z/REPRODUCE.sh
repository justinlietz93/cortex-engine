#!/usr/bin/env bash
set -euo pipefail
export PYTHONDONTWRITEBYTECODE=1
ROOT="$(cd "$(dirname "$0")" && pwd)"
python3 "$ROOT/source/native_color_flux.py"
python3 -m unittest discover -s "$ROOT/tests" -p 'test_*.py' -v
