from pathlib import Path
import json
root=Path(__file__).resolve().parents[1]
s=json.loads((root/"results/summary.json").read_text())
assert s["all_gates_pass"]
print(json.dumps(s,indent=2))
