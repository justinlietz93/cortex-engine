#!/usr/bin/env bash
set -euo pipefail
export PYTHONDONTWRITEBYTECODE=1
ROOT="$(cd "$(dirname "$0")" && pwd)"
find "$ROOT" -type d -name __pycache__ -prune -exec rm -rf {} +
find "$ROOT" -type f -name "*.pyc" -delete
python "$ROOT/source/native_lepton_hypercharge_yukawa.py" 2>&1 | tee "$ROOT/evidence/local_run.txt"
python "$ROOT/source/symbolic_audit.py" 2>&1 | tee "$ROOT/evidence/symbolic_audit.txt"
python -m unittest discover -s "$ROOT/tests" -p 'test_*.py' -v 2>&1 | sed -E 's/Ran ([0-9]+) tests in [0-9.]+s/Ran \1 tests/' | tee "$ROOT/evidence/test_run.txt"
find "$ROOT" -type d -name __pycache__ -prune -exec rm -rf {} +
find "$ROOT" -type f -name "*.pyc" -delete
python - <<'PY' "$ROOT"
from pathlib import Path
import hashlib
import sys
root = Path(sys.argv[1])
manifest = root / "MANIFEST.sha256"
lines = []
for path in sorted(root.rglob("*")):
    if not path.is_file() or path == manifest:
        continue
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    lines.append(f"{digest}  {path.relative_to(root)}")
manifest.write_text("\n".join(lines) + "\n", encoding="utf-8")
print("manifest entries", len(lines))
PY
