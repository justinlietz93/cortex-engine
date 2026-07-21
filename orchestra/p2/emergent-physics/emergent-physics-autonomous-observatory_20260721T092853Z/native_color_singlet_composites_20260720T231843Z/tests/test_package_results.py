from __future__ import annotations

import json
from pathlib import Path

PACKAGE = Path(__file__).resolve().parents[1]
RESULTS = PACKAGE / "results"


def read_json(name: str):
    return json.loads((RESULTS / name).read_text(encoding="utf-8"))


def test_all_research_gates_pass() -> None:
    gates = read_json("gate_matrix.json")
    assert len(gates) == 8
    assert all(gate["status"] == "PASS" for gate in gates)


def test_summary_passes_and_preserves_boundary() -> None:
    summary = read_json("summary.json")
    assert summary["all_gates_pass"] is True
    assert summary["hydrogen_readiness"]["atom_found"] is False
    assert summary["static_boundary"]["finite_radius_ground_state_selected_by_current_terms_alone"] is False


def test_symbolic_audit_passes() -> None:
    audit = read_json("independent_symbolic_audit.json")
    assert audit["all_exact_checks_pass"] is True


def test_history_snapshot_count() -> None:
    hashes = read_json("../evidence/UPSTREAM_SNAPSHOT_HASHES.json")
    assert len(hashes) >= 10


def test_required_figures_exist() -> None:
    figures = sorted((PACKAGE / "figures").glob("*.png"))
    assert len(figures) == 7
    assert all(path.stat().st_size > 10_000 for path in figures)
