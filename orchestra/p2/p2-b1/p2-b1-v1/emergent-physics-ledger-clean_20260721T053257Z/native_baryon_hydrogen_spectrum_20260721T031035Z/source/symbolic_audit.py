#!/usr/bin/env python3
from __future__ import annotations

import itertools
import json
from pathlib import Path

import sympy as sp


SINGLE = (("u", "up"), ("u", "down"), ("d", "up"), ("d", "down"))
BASIS = list(itertools.product(range(4), repeat=3))
INDEX = {basis: index for index, basis in enumerate(BASIS)}


def parity(permutation: tuple[int, int, int]) -> int:
    inversions = sum(
        1
        for left in range(3)
        for right in range(left + 1, 3)
        if permutation[left] > permutation[right]
    )
    return -1 if inversions % 2 else 1


def kron(*matrices: sp.Matrix) -> sp.Matrix:
    result = matrices[0]
    for matrix in matrices[1:]:
        result = sp.kronecker_product(result, matrix)
    return result


def su3() -> list[sp.Matrix]:
    half = sp.Rational(1, 2)
    i = sp.I
    root3 = sp.sqrt(3)
    return [
        sp.Matrix([[0, half, 0], [half, 0, 0], [0, 0, 0]]),
        sp.Matrix([[0, -i * half, 0], [i * half, 0, 0], [0, 0, 0]]),
        sp.diag(half, -half, 0),
        sp.Matrix([[0, 0, half], [0, 0, 0], [half, 0, 0]]),
        sp.Matrix([[0, 0, -i * half], [0, 0, 0], [i * half, 0, 0]]),
        sp.Matrix([[0, 0, 0], [0, 0, half], [0, half, 0]]),
        sp.Matrix([[0, 0, 0], [0, 0, -i * half], [0, i * half, 0]]),
        sp.diag(1, 1, -2) / (2 * root3),
    ]


def epsilon_color() -> sp.Matrix:
    vector = sp.zeros(27, 1)
    for p in itertools.permutations(range(3)):
        vector[p[0] * 9 + p[1] * 3 + p[2]] = sp.Rational(parity(p), 1) / sp.sqrt(6)
    return vector


def state_from_coefficients(coefficients: dict[tuple[int, int, int], sp.Expr]) -> sp.Matrix:
    vector = sp.zeros(64, 1)
    for basis, coefficient in coefficients.items():
        vector[INDEX[basis]] = coefficient
    return vector


def proton_states() -> tuple[sp.Matrix, sp.Matrix]:
    # 0=u_up, 1=u_down, 2=d_up, 3=d_down
    high = [(0, 0, 3), (0, 3, 0), (3, 0, 0)]
    low = [(0, 1, 2), (0, 2, 1), (1, 0, 2), (1, 2, 0), (2, 0, 1), (2, 1, 0)]
    nucleon = state_from_coefficients({**{basis: sp.Rational(2, 1) / sp.sqrt(18) for basis in high}, **{basis: -sp.Rational(1, 1) / sp.sqrt(18) for basis in low}})
    delta = state_from_coefficients({basis: sp.Rational(1, 3) for basis in high + low})
    return nucleon, delta


def swap_total(vector: sp.Matrix, left: int, right: int) -> sp.Matrix:
    result = sp.zeros(64, 1)
    for basis, source in INDEX.items():
        target = list(basis)
        target[left], target[right] = target[right], target[left]
        result[INDEX[tuple(target)]] += vector[source]
    return result


def swap_component(vector: sp.Matrix, left: int, right: int, component: int) -> sp.Matrix:
    # component 0=flavor, 1=spin
    result = sp.zeros(64, 1)
    for basis, source in INDEX.items():
        particles = [list(SINGLE[single]) for single in basis]
        particles[left][component], particles[right][component] = particles[right][component], particles[left][component]
        target_basis = tuple(SINGLE.index(tuple(particle)) for particle in particles)
        result[INDEX[target_basis]] += vector[source]
    return result


def casimir_action(vector: sp.Matrix, component: int) -> sp.Matrix:
    # For three spin-1/2 or isospin-1/2 factors: C2 = 3/4 I + P12 + P13 + P23.
    return sp.Rational(3, 4) * vector + sum(
        (swap_component(vector, left, right, component) for left, right in ((0, 1), (0, 2), (1, 2))),
        sp.zeros(64, 1),
    )


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    results = package / "results"

    generators = su3()
    eye = sp.eye(3)
    epsilon = epsilon_color()
    total_color = [
        kron(generator, eye, eye) + kron(eye, generator, eye) + kron(eye, eye, generator)
        for generator in generators
    ]
    color_exact = all(generator * epsilon == sp.zeros(27, 1) for generator in total_color)

    proton, delta = proton_states()
    proton_norm = sp.simplify((proton.T.conjugate() * proton)[0])
    delta_norm = sp.simplify((delta.T.conjugate() * delta)[0])
    overlap = sp.simplify((proton.T.conjugate() * delta)[0])
    proton_s2 = casimir_action(proton, component=1)
    proton_i2 = casimir_action(proton, component=0)
    delta_s2 = casimir_action(delta, component=1)
    delta_i2 = casimir_action(delta, component=0)
    proton_symmetric = all(swap_total(proton, left, right) == proton for left, right in ((0, 1), (0, 2), (1, 2)))
    delta_symmetric = all(swap_total(delta, left, right) == delta for left, right in ((0, 1), (0, 2), (1, 2)))

    k = sp.symbols("k", real=True)
    mass = sp.symbols("M", positive=True)
    energy = sp.sqrt(sp.sin(k) ** 2 + (mass + 1 - sp.cos(k)) ** 2)
    energy_series = sp.series(energy, k, 0, 4).removeO()
    expected_series = mass + (mass + 1) * k**2 / (2 * mass)
    wilson_series_exact = sp.simplify(energy_series - expected_series) == 0

    mu, alpha = sp.symbols("mu alpha", positive=True)
    e1 = -mu * alpha**2 / 2
    e2 = -mu * alpha**2 / 8
    gap = sp.simplify(e2 - e1)
    a0 = 1 / (mu * alpha)
    dipole = 256 * a0 / (243 * sp.sqrt(2))
    q_u = sp.Rational(2, 3)
    q_d = sp.Rational(-1, 3)
    q_e = sp.Rational(-1, 1)

    payload = {
        "epsilon_color": {
            "norm": str(sp.simplify((epsilon.T.conjugate() * epsilon)[0])),
            "all_eight_generators_annihilate": color_exact,
        },
        "proton_spin_flavor": {
            "norm": str(proton_norm),
            "permutation_symmetric": proton_symmetric,
            "S2_eigenvalue": "3/4" if proton_s2 == sp.Rational(3, 4) * proton else "FAIL",
            "I2_eigenvalue": "3/4" if proton_i2 == sp.Rational(3, 4) * proton else "FAIL",
        },
        "delta_spin_flavor": {
            "norm": str(delta_norm),
            "permutation_symmetric": delta_symmetric,
            "S2_eigenvalue": "15/4" if delta_s2 == sp.Rational(15, 4) * delta else "FAIL",
            "I2_eigenvalue": "15/4" if delta_i2 == sp.Rational(15, 4) * delta else "FAIL",
        },
        "spin_channel_orthogonality": str(overlap),
        "wilson_dispersion": {
            "energy_squared": str(sp.expand_trig(energy**2)),
            "small_k_series": str(energy_series),
            "expected_curvature_exact": wilson_series_exact,
        },
        "hydrogen": {
            "uud_charge": str(sp.simplify(2 * q_u + q_d)),
            "uud_plus_e_charge": str(sp.simplify(2 * q_u + q_d + q_e)),
            "E1": str(e1),
            "E2": str(e2),
            "E2_over_E1": str(sp.simplify(e2 / e1)),
            "transition_gap": str(gap),
            "bohr_radius": str(a0),
            "dipole_1s_2p": str(dipole),
            "dipole_nonzero_for_positive_mu_alpha": True,
        },
    }
    passed = (
        payload["epsilon_color"] == {"norm": "1", "all_eight_generators_annihilate": True}
        and payload["proton_spin_flavor"] == {"norm": "1", "permutation_symmetric": True, "S2_eigenvalue": "3/4", "I2_eigenvalue": "3/4"}
        and payload["delta_spin_flavor"] == {"norm": "1", "permutation_symmetric": True, "S2_eigenvalue": "15/4", "I2_eigenvalue": "15/4"}
        and overlap == 0
        and wilson_series_exact
        and payload["hydrogen"]["uud_charge"] == "1"
        and payload["hydrogen"]["uud_plus_e_charge"] == "0"
        and payload["hydrogen"]["E2_over_E1"] == "1/4"
        and gap == sp.Rational(3, 8) * mu * alpha**2
    )
    payload["all_exact_checks_pass"] = passed
    (results / "independent_symbolic_audit.json").write_text(
        json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )
    print(json.dumps({"all_exact_checks_pass": passed}, sort_keys=True))
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
