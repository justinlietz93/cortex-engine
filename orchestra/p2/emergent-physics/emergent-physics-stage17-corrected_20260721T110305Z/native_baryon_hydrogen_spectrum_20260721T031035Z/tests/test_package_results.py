from __future__ import annotations

import json
from pathlib import Path

PACKAGE = Path(__file__).resolve().parents[1]
RESULTS = PACKAGE / "results"


def read_json(name: str):
    return json.loads((RESULTS / name).read_text(encoding="utf-8"))


def test_summary_closes_native_atom() -> None:
    summary = read_json("summary.json")
    assert summary["all_gates_pass"] is True
    assert summary["native_status"]["native_hydrogen_like_bound_state"] is True
    assert summary["native_status"]["propagating_color_singlet_uud_packet"] is True


def test_spin_boundary_preserved() -> None:
    summary = read_json("summary.json")
    assert summary["native_status"]["current_operator_splits_spin_masses"] is False
    assert "does not split" in summary["new_exact_boundary"]


def test_upstream_history_count() -> None:
    ledger = json.loads((PACKAGE / "evidence" / "UPSTREAM_SNAPSHOT_HASHES.json").read_text(encoding="utf-8"))
    assert len(ledger) == 11
