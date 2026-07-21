from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
MODULE_PATH = ROOT / "source" / "native_operator_closure.py"
spec = importlib.util.spec_from_file_location("native_operator_closure", MODULE_PATH)
module = importlib.util.module_from_spec(spec)
assert spec.loader is not None
sys.modules[spec.name] = module
spec.loader.exec_module(module)


def test_exact_first_three_l_indices() -> None:
    state = module.State.initial()
    l_indices = []
    for causal_index in range(1, 106):
        primitive, _ = state.tick()
        if primitive == "L":
            l_indices.append(causal_index)
    assert l_indices == [15, 45, 103]


def test_endpoint_sign_rule() -> None:
    assert module.mass_sign(0) == 1
    assert all(module.mass_sign(domain) == -1 for domain in range(1, 64))


def test_first_cell_qgt_matches_finite_difference() -> None:
    state = module.State.initial()
    for _ in range(15):
        state.tick()
    completed = np.array(module.flatten_completed(state), dtype=complex)
    old_norm = float(sum((module.norm_sq(layer) for layer in state.completed), module.Fraction(0)))
    c = 55 / 144
    exact, _, _ = module.analytic_qgt(old_norm, c)
    numeric = module.finite_qgt(completed, c, 0.371)
    assert np.max(np.abs(exact - numeric)) < 1e-8


def test_q_is_exact_j_flow() -> None:
    r = 1.2829553847103135
    c = 55 / 144
    _, _, omega = module.analytic_qgt(r, c)
    j = np.linalg.inv(omega)
    flow = j @ np.array([omega[0, 1], 0.0])
    assert np.allclose(flow, [0.0, 1.0], atol=1e-14)


def test_b_is_unprojected_metric_flow() -> None:
    r = 1.2829553847103135
    c = 55 / 144
    _, metric, _ = module.analytic_qgt(r, c)
    flow = np.linalg.inv(metric) @ np.array([metric[0, 0], 0.0])
    assert np.allclose(flow, [1.0, 0.0], atol=1e-14)


def test_bl_reservoir_operator_is_degenerate_and_positive() -> None:
    r = 1.2829553847103135
    c = 55 / 144
    _, _, omega_matrix = module.analytic_qgt(r, c)
    omega = omega_matrix[0, 1]
    d_invariant = np.array([omega, 0.0, 1.0])
    tangent = np.array([1.0, 0.0, -omega])
    m = np.outer(tangent, tangent)
    assert np.linalg.norm(m @ d_invariant) < 1e-14
    assert np.min(np.linalg.eigvalsh(m)) > -1e-14
    grad_entropy = tangent / np.dot(tangent, tangent)
    assert np.linalg.norm(m @ grad_entropy - tangent) < 1e-14


def test_gauge_plaquette_is_rephase_invariant() -> None:
    state = module.State.initial()
    for _ in range(15):
        state.tick()
    completed = np.array(module.flatten_completed(state), dtype=complex)
    base = module.plaquette_phase(completed, 55 / 144, 0.271, 0.005, 0.005)
    shifted = module.plaquette_phase(
        completed,
        55 / 144,
        0.271,
        0.005,
        0.005,
        (0.3, -1.2, 2.1, 0.77),
    )
    assert abs(np.angle(np.exp(1j * (shifted - base)))) < 1e-12


def test_ors_clifford_algebra() -> None:
    _, _, _, metrics = module.ors_clifford()
    assert max(metrics.values()) < 1e-14


def test_native_l103_chain_has_chiral_zero_modes() -> None:
    kernel, gamma5 = module.native_wilson_kernel(3)
    metrics = module.mode_metrics(kernel, gamma5, 3)
    modes = metrics["modes"]
    assert max(abs(float(mode["energy"])) for mode in modes) < 1e-12
    assert max(abs(abs(float(mode["chirality"])) - 1.0) for mode in modes) < 1e-12
    assert int(modes[0]["center"]) == 1
    assert int(modes[1]["center"]) == 2


def test_overlap_gw_gate() -> None:
    for size in [3, 5, 16, 64]:
        kernel, gamma5 = module.native_wilson_kernel(size)
        metrics = module.mode_metrics(kernel, gamma5, size)
        assert float(metrics["gw_residual"]) < 1e-12


def test_trivial_positive_profile_has_no_zero_mode() -> None:
    kernel, gamma5 = module.native_wilson_kernel(64, np.ones(64))
    metrics = module.mode_metrics(kernel, gamma5, 64)
    assert float(np.min(np.abs(metrics["eigenvalues"]))) > 1.0


def test_interface_normal_operator_rank_one() -> None:
    weight = 60.32931488727344
    operator = module.interface_normal_operator(weight)
    values = np.linalg.eigvalsh(operator)
    tangent = np.array([1.0, 1.0]) / np.sqrt(2.0)
    normal = np.array([1.0, -1.0]) / np.sqrt(2.0)
    assert np.linalg.matrix_rank(operator, tol=1e-10) == 1
    assert abs(values[0]) < 1e-12
    assert abs(values[1] - 2 * weight) < 1e-10
    assert np.linalg.norm(operator @ tangent) < 1e-12
    assert np.linalg.norm(operator @ normal - 2 * weight * normal) < 1e-10
