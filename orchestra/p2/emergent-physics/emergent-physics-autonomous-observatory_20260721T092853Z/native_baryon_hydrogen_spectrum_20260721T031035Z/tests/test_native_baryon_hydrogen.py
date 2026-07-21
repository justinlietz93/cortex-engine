from __future__ import annotations

import json
import math
import sys
from pathlib import Path

import numpy as np

SOURCE = Path(__file__).resolve().parents[1] / "source"
sys.path.insert(0, str(SOURCE))

import native_baryon_hydrogen as nbh  # noqa: E402


def test_exact_recurrence_handoff_indices() -> None:
    rows = nbh.recurrence_handoffs(8)
    assert [row["causal_index"] for row in rows] == [15, 45, 103, 220, 455, 923, 1860, 3735]


def test_epsilon_color_singlet() -> None:
    certificate = nbh.epsilon_color_certificate()
    assert certificate["norm_residual"] < 1e-12
    assert certificate["generator_action_max_residual"] < 1e-12
    assert abs(certificate["casimir_expectation"]) < 1e-12


def test_spin_flavor_channels() -> None:
    certificate, _ = nbh.spin_flavor_certificate()
    assert certificate["proton_nucleon_delta_overlap"] < 1e-12
    assert certificate["neutron_nucleon_delta_overlap"] < 1e-12
    for row in certificate["channels"]:
        expected = 0.75 if row["spin_flavor_branch"] == "nucleon" else 3.75
        assert abs(row["S2"] - expected) < 1e-12
        assert abs(row["I2"] - expected) < 1e-12
        assert row["permutation_symmetry_max_residual"] < 1e-12


def test_ground_relative_hamiltonian_is_symmetric_and_localized() -> None:
    data = nbh.baryon_relative_spectrum(radius=16, eigen_count=5)
    assert data["hamiltonian_hermiticity_residual"] < 1e-12
    assert data["s3_symmetry_max_residual"] < 1e-12
    assert 1.0 < data["mean_outer_span"] < 2.0
    assert 1.5 < data["rms_outer_span"] < 2.0
    assert 0.1 < data["coincident_probability"] < 0.2


def test_baryon_ground_energy_converges() -> None:
    rows = nbh.baryon_convergence()
    tail = [row["relative_ground_energy"] for row in rows[-3:]]
    assert max(tail) - min(tail) < 1e-7


def test_baryon_rest_mass_uses_only_native_terms() -> None:
    data = nbh.baryon_relative_spectrum(radius=16, eigen_count=4)
    assert abs(data["rest_mass"] - (3 * nbh.M0 + data["relative_ground_energy"])) < 1e-12
    assert data["rest_mass"] > 3 * nbh.M0


def test_wilson_dispersion_direct_matrix_match() -> None:
    data = nbh.baryon_relative_spectrum(radius=12, eigen_count=4)
    certificate, _ = nbh.dispersion_certificate(data["rest_mass"], size=32)
    assert certificate["direct_matrix_vs_formula_max_residual"] < 1e-11
    assert certificate["whole_packet_handoff_residual"] < 1e-12


def test_native_alpha_is_gauss_normalization() -> None:
    assert abs(nbh.ALPHA_NATIVE - 1.0 / (4.0 * math.pi)) < 1e-15


def test_hydrogen_bound_states_and_degeneracy() -> None:
    baryon = nbh.baryon_relative_spectrum(radius=16, eigen_count=4)
    certificate, rows, _ = nbh.hydrogen_certificate(baryon["rest_mass"])
    energies = {row["state"]: row["numerical_energy"] for row in rows}
    assert energies["1s"] < energies["2s"] < 0.0
    assert energies["2p"] < 0.0
    assert abs(energies["2s"] - energies["2p"]) < 1e-8
    assert certificate["bound_state_closed"] is True


def test_hydrogen_numeric_matches_analytic() -> None:
    baryon = nbh.baryon_relative_spectrum(radius=16, eigen_count=4)
    _, rows, _ = nbh.hydrogen_certificate(baryon["rest_mass"])
    assert max(abs(row["relative_error"]) for row in rows) < 5e-5


def test_2p_to_1s_dipole_nonzero() -> None:
    baryon = nbh.baryon_relative_spectrum(radius=16, eigen_count=4)
    certificate, _, _ = nbh.hydrogen_certificate(baryon["rest_mass"])
    assert certificate["dipole_matrix_numeric"] > 0.0
    assert abs(certificate["dipole_relative_error"]) < 5e-5
    assert certificate["transition_gap_2p_to_1s"] > 0.0


def test_repulsive_control_does_not_bind() -> None:
    baryon = nbh.baryon_relative_spectrum(radius=16, eigen_count=4)
    certificate, _, _ = nbh.hydrogen_certificate(baryon["rest_mass"])
    assert certificate["repulsive_control_lowest_energy"] > 0.0


def test_spin_mass_degeneracy_is_explicit_boundary() -> None:
    certificate, _ = nbh.spin_flavor_certificate()
    assert certificate["mass_split_from_current_operator"] == 0.0


def test_result_gates_pass() -> None:
    package = Path(__file__).resolve().parents[1]
    gates = json.loads((package / "results" / "gate_matrix.json").read_text(encoding="utf-8"))
    assert len(gates) == 9
    assert all(gate["status"] == "PASS" for gate in gates)


def test_symbolic_audit_passes() -> None:
    package = Path(__file__).resolve().parents[1]
    audit = json.loads((package / "results" / "independent_symbolic_audit.json").read_text(encoding="utf-8"))
    assert audit["all_exact_checks_pass"] is True


def test_required_figures_exist() -> None:
    package = Path(__file__).resolve().parents[1]
    figures = sorted((package / "figures").glob("*.png"))
    assert len(figures) == 9
    assert all(path.stat().st_size > 20_000 for path in figures)
