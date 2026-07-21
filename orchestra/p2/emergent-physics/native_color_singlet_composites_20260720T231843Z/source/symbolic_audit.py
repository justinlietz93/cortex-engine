#!/usr/bin/env python3
from __future__ import annotations

import json
from itertools import permutations
from pathlib import Path

import sympy as sp


def kron(*matrices: sp.Matrix) -> sp.Matrix:
    result = matrices[0]
    for matrix in matrices[1:]:
        result = sp.kronecker_product(result, matrix)
    return result


def standard_su3() -> list[sp.Matrix]:
    i = sp.I
    half = sp.Rational(1, 2)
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


def parity(permutation: tuple[int, int, int]) -> int:
    inversions = sum(
        1
        for left in range(3)
        for right in range(left + 1, 3)
        if permutation[left] > permutation[right]
    )
    return -1 if inversions % 2 else 1


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    results = package / "results"
    generators = standard_su3()
    eye = sp.eye(3)

    meson_generators = [kron(t, eye) - kron(eye, t.conjugate()) for t in generators]
    baryon_generators = [
        kron(t, eye, eye) + kron(eye, t, eye) + kron(eye, eye, t)
        for t in generators
    ]

    meson = sp.zeros(9, 1)
    for color in range(3):
        meson[3 * color + color] = 1 / sp.sqrt(3)

    baryon = sp.zeros(27, 1)
    for p in permutations(range(3)):
        baryon[p[0] * 9 + p[1] * 3 + p[2]] = parity(p) / sp.sqrt(6)

    symmetric_rgb = sp.zeros(27, 1)
    for p in permutations(range(3)):
        symmetric_rgb[p[0] * 9 + p[1] * 3 + p[2]] = 1 / sp.sqrt(6)

    meson_stack = sp.Matrix.vstack(*meson_generators)
    baryon_stack = sp.Matrix.vstack(*baryon_generators)
    meson_nullspace = meson_stack.nullspace()
    baryon_nullspace = baryon_stack.nullspace()

    meson_casimir = sum((g * g for g in meson_generators), sp.zeros(9))
    baryon_casimir = sum((g * g for g in baryon_generators), sp.zeros(27))

    meson_pair = sum(
        (kron(t, -t.conjugate()) for t in generators),
        sp.zeros(9),
    )
    baryon_pair_12 = sum((kron(t, t, eye) for t in generators), sp.zeros(27))
    baryon_pair_13 = sum((kron(t, eye, t) for t in generators), sp.zeros(27))
    baryon_pair_23 = sum((kron(eye, t, t) for t in generators), sp.zeros(27))

    q_matrices = []
    q_components = []
    for color in range(3):
        ket = sp.zeros(3, 1)
        ket[color] = 1
        q = ket * ket.T - eye / 3
        q_matrices.append(q)
        q_components.append([sp.simplify(2 * sp.trace(q * t)) for t in generators])

    q_norms = [sp.simplify(sum(component * component for component in row)) for row in q_components]
    q_sum = sp.simplify(sum(q_matrices, sp.zeros(3)))

    q_u = sp.Rational(2, 3)
    q_d = sp.Rational(-1, 3)
    q_e = sp.Rational(-1, 1)

    omega = -sp.Rational(1, 2) + sp.I * sp.sqrt(3) / 2

    payload = {
        "meson": {
            "generator_action_exact_zero": all(g * meson == sp.zeros(9, 1) for g in meson_generators),
            "invariant_nullspace_dimension": len(meson_nullspace),
            "casimir_eigenvalues": {str(key): int(value) for key, value in meson_casimir.eigenvals().items()},
            "pair_correlation": str(sp.simplify((meson.T.conjugate() * meson_pair * meson)[0])),
            "norm": str(sp.simplify((meson.T.conjugate() * meson)[0])),
        },
        "baryon": {
            "generator_action_exact_zero": all(g * baryon == sp.zeros(27, 1) for g in baryon_generators),
            "invariant_nullspace_dimension": len(baryon_nullspace),
            "casimir_eigenvalues": {str(key): int(value) for key, value in baryon_casimir.eigenvals().items()},
            "pair_correlations": [
                str(sp.simplify((baryon.T.conjugate() * operator * baryon)[0]))
                for operator in (baryon_pair_12, baryon_pair_13, baryon_pair_23)
            ],
            "norm": str(sp.simplify((baryon.T.conjugate() * baryon)[0])),
            "symmetric_rgb_casimir_expectation": str(sp.simplify((symmetric_rgb.T.conjugate() * baryon_casimir * symmetric_rgb)[0])),
        },
        "color_burdens": {
            "components": [[str(value) for value in row] for row in q_components],
            "norms": [str(value) for value in q_norms],
            "sum_exact_zero": q_sum == sp.zeros(3),
        },
        "center": {
            "omega_cubed": str(sp.simplify(omega**3)),
            "meson_center_phase": str(sp.simplify(omega * sp.conjugate(omega))),
            "baryon_center_phase": str(sp.simplify(omega**3)),
        },
        "charges": {
            "uud": str(sp.simplify(2 * q_u + q_d)),
            "udd": str(sp.simplify(q_u + 2 * q_d)),
            "uud_plus_e": str(sp.simplify(2 * q_u + q_d + q_e)),
        },
    }

    passed = (
        payload["meson"]["generator_action_exact_zero"]
        and payload["meson"]["invariant_nullspace_dimension"] == 1
        and payload["meson"]["casimir_eigenvalues"] == {"0": 1, "3": 8}
        and payload["meson"]["pair_correlation"] == "-4/3"
        and payload["baryon"]["generator_action_exact_zero"]
        and payload["baryon"]["invariant_nullspace_dimension"] == 1
        and payload["baryon"]["casimir_eigenvalues"] == {"0": 1, "3": 16, "6": 10}
        and payload["baryon"]["pair_correlations"] == ["-2/3", "-2/3", "-2/3"]
        and payload["baryon"]["symmetric_rgb_casimir_expectation"] == "6"
        and payload["color_burdens"]["sum_exact_zero"]
        and payload["color_burdens"]["norms"] == ["4/3", "4/3", "4/3"]
        and payload["center"]["omega_cubed"] == "1"
        and payload["charges"] == {"uud": "1", "udd": "0", "uud_plus_e": "0"}
    )
    payload["all_exact_checks_pass"] = passed
    (results / "independent_symbolic_audit.json").write_text(
        json.dumps(payload, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )
    print(json.dumps({"all_exact_checks_pass": passed}, sort_keys=True))
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
