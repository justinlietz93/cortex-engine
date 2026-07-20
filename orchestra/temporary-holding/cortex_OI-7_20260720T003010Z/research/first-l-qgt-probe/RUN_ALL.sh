#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

python -m unittest discover -s tests -v | tee results/python_tests.txt
./exact_oracle.py --ticks 103 --output results > results/run_stdout.json
./sympy_first_l_qgt.py > results/sympy_stdout.json
./render_figures.py > results/render_stdout.json
jupyter nbconvert \
  --to notebook \
  --execute notebooks/first_l_qgt_probe.ipynb \
  --output first_l_qgt_probe.executed.ipynb \
  --output-dir notebooks \
  --ExecutePreprocessor.timeout=120

if command -v cargo >/dev/null 2>&1; then
  (
    cd ../../orthad-engine
    cargo run --release -p orthad-core --example oi7_first_l_qgt_probe -- 103 ../research/first-l-qgt-probe/results/rust-engine
  )
else
  printf '%s\n' 'SKIP: cargo is not installed; the actual-engine Rust probe was not executed.'
fi

if command -v lake >/dev/null 2>&1; then
  (
    cd lean
    lake env lean FirstLQGT.lean
  )
else
  printf '%s\n' 'SKIP: Lean/lake is not installed; the Lean companion was not executed.'
fi
