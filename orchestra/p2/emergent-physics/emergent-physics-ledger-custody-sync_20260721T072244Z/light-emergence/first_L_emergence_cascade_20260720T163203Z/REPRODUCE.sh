#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
python source/first_l_emergence_cascade.py | tee evidence/local_run.txt
python - <<'PY'
import json
from pathlib import Path
summary = json.loads(Path('results/summary.json').read_text())
assert summary['all_gates_pass'] is True
print('PASS: first-L dependent emergence cascade')
PY
