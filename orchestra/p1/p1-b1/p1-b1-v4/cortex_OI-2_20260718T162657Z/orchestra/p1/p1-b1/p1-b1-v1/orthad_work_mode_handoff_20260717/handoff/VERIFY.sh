#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
required=(
  00_executive_narrative.md
  01_state_snapshot.json
  02_active_context.md
  13_completion_status.md
  03_concept_map.mmd
  04_decision_log.md
  05_liminal_space.md
  06_next_actions.md
  07_environment_spec.md
  assets
)
for p in "${required[@]}"; do
  test -e "$p" || { echo "FAIL missing $p"; exit 1; }
done
python3 - <<'PY2'
import json
from pathlib import Path
obj=json.loads(Path('01_state_snapshot.json').read_text())
for key in ['timestamp','domain','status','focus']:
    assert key in obj, key
assert obj['status'] in ['stable','volatile','integration_ready','complete']
text=Path('03_concept_map.mmd').read_text().splitlines()
assert text and text[0].strip() == 'mindmap'
assert any('root((' in line for line in text)
print('PASS json schema minimum + Mermaid structural checks')
PY2
actual=$(sha256sum source_material/controls/ORTHAD_RATIFIED_RULES_v1.2.md | awk '{print $1}')
test "$actual" = "b0a6a4a389c9a90f335c6da90e2b7314773c78b7d85c5f48e7a603d4255bf1d1" || { echo "FAIL active rule hash $actual"; exit 1; }
echo "PASS active rule hash $actual"
sha256sum -c MANIFEST_SHA256.txt
echo "PASS complete handoff manifest"
