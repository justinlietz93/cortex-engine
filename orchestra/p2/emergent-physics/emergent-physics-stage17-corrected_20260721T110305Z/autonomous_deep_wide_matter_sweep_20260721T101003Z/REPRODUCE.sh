#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
python "$ROOT/source/validate_assembly_overlap.py"
python "$ROOT/source/deep_wide_sweep.py"
python "$ROOT/source/refine_plaquettes.py"
python "$ROOT/source/finalize_prediction_evaluation.py"
python "$ROOT/source/execute_notebook.py"
python -m unittest discover -s "$ROOT/tests" -v
