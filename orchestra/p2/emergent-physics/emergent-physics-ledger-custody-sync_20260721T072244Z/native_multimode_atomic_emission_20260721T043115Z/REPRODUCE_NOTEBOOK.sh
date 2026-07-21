#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"
export MPLCONFIGDIR="${MPLCONFIGDIR:-/tmp/matplotlib-native-multimode-emission-notebook}"
export MPLBACKEND="Agg"
python source/build_notebook.py
python source/execute_notebook.py
python source/validate_notebook.py
