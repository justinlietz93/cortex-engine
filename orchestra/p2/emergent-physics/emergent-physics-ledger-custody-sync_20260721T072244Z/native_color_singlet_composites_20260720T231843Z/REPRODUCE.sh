#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"
python source/native_color_singlet_composites.py
python source/symbolic_audit.py
python source/build_notebook.py >/dev/null
python source/execute_notebook.py
pytest -q
sha256sum -c MANIFEST_SHA256.txt
