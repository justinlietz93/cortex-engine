from __future__ import annotations

import csv
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"


def test_gate_matrix_has_six_direct_passes() -> None:
    gates = json.loads((RESULTS / "gate_matrix.json").read_text())
    direct = [gate for gate in gates if gate["gate"].startswith("G") and gate["status"] == "PASS"]
    assert len(direct) == 6
    assert sum(gate["status"] == "NOT_CLOSED" for gate in gates) == 2


def test_summary_preserves_time_boundary() -> None:
    summary = json.loads((RESULTS / "summary.json").read_text())
    assert summary["causal_index_is_not_physical_time"] is True
    assert summary["runtime_l_indices"] == [15, 45, 103]


def test_native_wall_has_zero_direct_primitive_q_weight() -> None:
    payload = json.loads((RESULTS / "native_charge_host.json").read_text())
    assert payload["direct_L45_wall_Q_weight_is_zero"] is True
    assert payload["direct_L45_wall_weight_under_primitive_Q_generator"] < 1e-12
    assert payload["matter_hypercharge_fixed_by_first_L_geometry"] is False


def test_plaquette_error_decreases() -> None:
    with (RESULTS / "gauge_plaquette_convergence.csv").open() as handle:
        rows = list(csv.DictReader(handle))
    errors = [float(row["absolute_curvature_error"]) for row in rows]
    assert all(right < left for left, right in zip(errors, errors[1:]))
    assert errors[-1] < 1e-3


def test_interface_operator_marks_yukawa_unfixed() -> None:
    with (RESULTS / "native_interface_normal_operator.csv").open() as handle:
        row = next(csv.DictReader(handle))
    assert int(row["operator_rank"]) == 1
    assert abs(float(row["normalized_eigenvalue_tangent"])) < 1e-12
    assert abs(float(row["normalized_eigenvalue_normal"]) - 2.0) < 1e-12
    assert row["electron_yukawa_scale_fixed"] == "False"


def test_all_figures_exist_and_nonempty() -> None:
    figures = sorted((ROOT / "figures").glob("*.png"))
    assert len(figures) == 6
    assert all(path.stat().st_size > 10_000 for path in figures)


def test_symbolic_audit() -> None:
    payload = json.loads((RESULTS / "symbolic_operator_audit.json").read_text())
    assert payload["dH_dc_minus_omega"] == "0"
    assert payload["J_grad_H"] == ["0", "1"]
    assert payload["G_grad_sigma"] == ["1", "0"]
    assert payload["reservoir_M_dI"] == ["0", "0", "0"]
    assert payload["two_dimensional_degeneracy_solution"] == [{"m11": "0", "m12": "0"}]
