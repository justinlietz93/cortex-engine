from __future__ import annotations

import sys
from fractions import Fraction
from itertools import permutations
from pathlib import Path

import numpy as np

SOURCE = Path(__file__).resolve().parents[1] / "source"
sys.path.insert(0, str(SOURCE))

import native_color_singlet_composites as ncs  # noqa: E402


def test_su3_generator_normalization() -> None:
    generators = ncs.standard_su3()
    gram = np.array([[np.trace(a @ b).real for b in generators] for a in generators])
    assert np.linalg.norm(gram - 0.5 * np.eye(8)) < 1e-12


def test_meson_singlet_annihilated() -> None:
    state = ncs.meson_singlet()
    assert max(np.linalg.norm(g @ state) for g in ncs.total_meson_generators()) < 1e-12


def test_meson_unique_invariant() -> None:
    assert ncs.invariant_nullity(ncs.total_meson_generators()) == 1


def test_meson_casimir_decomposition() -> None:
    spectrum = ncs.clustered_spectrum(ncs.quadratic_casimir(ncs.total_meson_generators()))
    assert spectrum == {"0": 1, "3": 8}


def test_meson_pair_correlation() -> None:
    assert abs(ncs.pair_correlations_meson(ncs.meson_singlet()) + 4.0 / 3.0) < 1e-12


def test_baryon_singlet_annihilated() -> None:
    state = ncs.baryon_singlet()
    assert max(np.linalg.norm(g @ state) for g in ncs.total_baryon_generators()) < 1e-12


def test_baryon_unique_invariant() -> None:
    assert ncs.invariant_nullity(ncs.total_baryon_generators()) == 1


def test_baryon_casimir_decomposition() -> None:
    spectrum = ncs.clustered_spectrum(ncs.quadratic_casimir(ncs.total_baryon_generators()))
    assert spectrum == {"0": 1, "3": 16, "6": 10}


def test_baryon_pair_correlations() -> None:
    values = ncs.pair_correlations_baryon(ncs.baryon_singlet())
    assert max(abs(value + 2.0 / 3.0) for value in values) < 1e-12


def test_symmetric_rgb_is_not_singlet() -> None:
    state = ncs.symmetric_rgb_state()
    casimir = ncs.quadratic_casimir(ncs.total_baryon_generators())
    assert abs(ncs.matrix_expectation(state, casimir) - 6.0) < 1e-12


def test_color_burdens_sum_and_norm() -> None:
    burdens = [ncs.color_components(matrix) for matrix in ncs.color_burden_matrices()]
    assert np.linalg.norm(np.sum(np.stack(burdens), axis=0)) < 1e-12
    assert all(abs(float(np.dot(b, b)) - 4.0 / 3.0) < 1e-12 for b in burdens)


def test_meson_chain_gauss_closure_and_cost() -> None:
    burden = ncs.color_components(ncs.color_burden_matrices()[0])
    separation = 7
    sources = np.zeros((separation + 1, 8))
    sources[0] = burden
    sources[-1] = -burden
    current, divergence = ncs.compact_chain_current(sources)
    assert np.linalg.norm(divergence - sources) < 1e-12
    assert abs(ncs.current_cost(current) - (4.0 / 3.0) * separation) < 1e-12


def test_baryon_chain_gauss_closure_cost_and_middle_flatness() -> None:
    burdens = [ncs.color_components(matrix) for matrix in ncs.color_burden_matrices()]
    span = 8
    energies = []
    for middle in range(1, span):
        sources = np.zeros((span + 1, 8))
        sources[0] = burdens[0]
        sources[middle] = burdens[1]
        sources[-1] = burdens[2]
        current, divergence = ncs.compact_chain_current(sources)
        assert np.linalg.norm(divergence - sources) < 1e-12
        energies.append(ncs.current_cost(current))
    assert max(energies) - min(energies) < 1e-12
    assert abs(energies[0] - (4.0 / 3.0) * span) < 1e-12


def test_baryon_color_permutation_invariance() -> None:
    burdens = [ncs.color_components(matrix) for matrix in ncs.color_burden_matrices()]
    energies = []
    for p in permutations(range(3)):
        sources = np.zeros((7, 8))
        sources[0] = burdens[p[0]]
        sources[3] = burdens[p[1]]
        sources[6] = burdens[p[2]]
        current, divergence = ncs.compact_chain_current(sources)
        assert np.linalg.norm(divergence - sources) < 1e-12
        energies.append(ncs.current_cost(current))
    assert max(energies) - min(energies) < 1e-12


def test_non_neutral_source_cannot_compactly_close() -> None:
    burden = ncs.color_components(ncs.color_burden_matrices()[0])
    sources = np.zeros((5, 8))
    sources[2] = burden
    incidence = ncs.incidence_matrix(5)
    residuals = []
    for dimension in range(8):
        solution, *_ = np.linalg.lstsq(incidence, sources[:, dimension], rcond=None)
        residuals.append(incidence @ solution - sources[:, dimension])
    residual = np.column_stack(residuals)
    assert np.linalg.norm(residual) > 0.1


def test_exact_composite_electric_charges() -> None:
    u = Fraction(2, 3)
    d = Fraction(-1, 3)
    e = Fraction(-1, 1)
    assert 2 * u + d == 1
    assert u + 2 * d == 0
    assert 2 * u + d + e == 0
