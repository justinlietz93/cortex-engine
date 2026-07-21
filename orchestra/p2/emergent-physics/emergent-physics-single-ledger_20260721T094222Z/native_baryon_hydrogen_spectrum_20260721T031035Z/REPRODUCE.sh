#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"
python source/native_baryon_hydrogen.py
python source/symbolic_audit.py
python -m pytest -q
python source/build_notebook.py
python source/check_executed_notebook.py
python source/validate_package.py
