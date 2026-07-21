#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"
export PYTHONPATH="$ROOT/source${PYTHONPATH:+:$PYTHONPATH}"
export MPLCONFIGDIR="${MPLCONFIGDIR:-/tmp/matplotlib-native-multimode-emission}"
export MPLBACKEND="Agg"
python source/native_multimode_atomic_emission.py
python source/symbolic_audit.py
python -m unittest discover -s tests -v
python source/validate_notebook.py
python source/verify_manifest.py
