#!/usr/bin/env python3
from __future__ import annotations

import csv
import hashlib
import importlib.util
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
module_path = ROOT / "source/deep_wide_sweep.py"
spec = importlib.util.spec_from_file_location("deep_wide_module", module_path)
module = importlib.util.module_from_spec(spec)
sys.modules["deep_wide_module"] = module
assert spec.loader is not None
spec.loader.exec_module(module)

assembly_path = ROOT / "upstream_snapshots/assembly_primitive_events_through_L455.csv"
with assembly_path.open() as handle:
    rows = list(csv.DictReader(handle))

state = module.ExactState.initial()
reference_word = []
checks = []
for row in rows:
    primitive, _ = state.tick()
    reference_word.append(primitive)
    checks.append(
        {
            "tick": int(row["tick"]),
            "primitive_match": primitive == row["primitive"],
            "u_match": state.u == int(row["u_hex"], 16),
            "v_match": state.v == int(row["v_hex"], 16),
            "product_match": state.u * state.v == int(row["product_hex"], 16),
            "domain_match": state.domain == int(row["domain"]),
            "k_match": state.k == int(row["local_position"]),
            "quarter_turns_match": state.quarter_turns == int(row["quarter_turns"]),
        }
    )

assembly_word = "".join(row["primitive"] for row in rows)
reference_word_text = "".join(reference_word)
payload = {
    "ticks": len(rows),
    "assembly_word_sha256": hashlib.sha256(assembly_word.encode()).hexdigest(),
    "reference_word_sha256": hashlib.sha256(reference_word_text.encode()).hexdigest(),
    "word_match": assembly_word == reference_word_text,
    "all_state_fields_match": all(
        all(value for key, value in check.items() if key != "tick") for check in checks
    ),
    "mismatch_count": sum(
        1
        for check in checks
        if not all(value for key, value in check.items() if key != "tick")
    ),
    "scope": "assembly kernel overlap through L455; exact unbounded recurrence continues beyond the fixed-limb range",
}
(ROOT / "evidence/ASSEMBLY_OVERLAP_VALIDATION.json").write_text(
    json.dumps(payload, indent=2) + "\n", encoding="utf-8"
)
print(json.dumps(payload, indent=2))
raise SystemExit(0 if payload["word_match"] and payload["all_state_fields_match"] else 1)
