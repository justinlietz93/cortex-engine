from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def load(name: str) -> dict:
    return json.loads((ROOT / "results" / name).read_text(encoding="utf-8"))


def test_summary_passes() -> None:
    payload = load("summary.json")
    assert payload["all_gates_pass"] is True
    assert payload["gates_passed"] == payload["gates_total"] == 8


def test_representation_is_complete() -> None:
    payload = load("first_generation_representation.json")
    assert payload["unique_singlet_solution"] == {
        "X_dR": "-2/3",
        "X_eR": "-2",
        "X_nuR": "0",
        "X_uR": "4/3",
    }


def test_anomaly_certificate() -> None:
    payload = load("anomaly_certificate.json")
    assert payload["all_local_anomalies_zero"] is True
    assert payload["global_SU2_parity_even"] is True
    assert payload["global_SU2_doublet_count"] == 4


def test_gate_matrix() -> None:
    payload = load("gate_matrix.json")
    assert payload["all_pass"] is True
    assert payload["passed"] == payload["total"] == 8
    assert all(row["status"] == "PASS" for row in payload["gates"])


def test_history_custody_files_exist() -> None:
    for name in ["CURRENT_CANON.md", "RESEARCH_HISTORY_LEDGER.md", "SUPERSESSION_LEDGER.md"]:
        assert (ROOT / name).is_file()
    assert (ROOT / "results" / "history_ledger.json").is_file()
