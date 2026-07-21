#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export MPLCONFIGDIR="${MPLCONFIGDIR:-/tmp/matplotlib-native-baryon-hydrogen}"
python source/native_baryon_transport_hydrogen.py
python source/symbolic_audit.py
python -m unittest discover -s tests -v
python source/build_notebook.py
python source/execute_notebook.py
