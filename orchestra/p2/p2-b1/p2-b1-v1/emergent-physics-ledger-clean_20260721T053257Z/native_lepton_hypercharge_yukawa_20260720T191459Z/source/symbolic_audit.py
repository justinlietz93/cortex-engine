#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import sympy as sp


def main() -> int:
    i = sp.I
    gamma5 = sp.Matrix([[0, -i], [i, 0]])
    gamma_mass = sp.diag(1, -1)
    gamma_derivative = -i * gamma5 * gamma_mass

    derivative = sp.Matrix(
        [
            [0, sp.Rational(1, 2), 0],
            [-sp.Rational(1, 2), 0, sp.Rational(1, 2)],
            [0, -sp.Rational(1, 2), 0],
        ]
    )
    laplacian = sp.Matrix([[1, -1, 0], [-1, 2, -1], [0, -1, 1]])
    mass_profile = sp.diag(1, -1, -1)
    kernel = sp.kronecker_product(-i * gamma_derivative, derivative) + sp.kronecker_product(
        gamma_mass, mass_profile + sp.Rational(1, 2) * laplacian
    )
    gamma5_full = sp.kronecker_product(gamma5, sp.eye(3))

    psi_left = sp.kronecker_product(
        sp.Matrix([1, -i]) / sp.sqrt(2), sp.Matrix([2, 3, 0]) / sp.sqrt(13)
    )
    psi_right = sp.kronecker_product(
        sp.Matrix([1, i]) / sp.sqrt(2), sp.Matrix([0, 1, -2]) / sp.sqrt(5)
    )
    eta = sp.Matrix([0, 1, -1]) / sp.sqrt(2)
    vertex = sp.kronecker_product(gamma_mass, sp.diag(*eta))
    amplitude = sp.simplify((sp.conjugate(psi_left).T * vertex * psi_right)[0])

    y_left, y_right, q = sp.symbols("Y_L Y_R q", real=True)
    solution = sp.solve(
        [
            sp.Rational(1, 2) + y_left / 2,
            -sp.Rational(1, 2) + y_left / 2 - q,
            y_right / 2 - q,
            -y_left + 1 + y_right,
        ],
        [y_left, y_right, q],
        dict=True,
    )

    payload = {
        "kernel_left_residual": [str(value) for value in kernel * psi_left],
        "kernel_right_residual": [str(value) for value in kernel * psi_right],
        "left_chirality": str(sp.simplify((sp.conjugate(psi_left).T * gamma5_full * psi_left)[0])),
        "right_chirality": str(sp.simplify((sp.conjugate(psi_right).T * gamma5_full * psi_right)[0])),
        "yukawa_exact": str(amplitude),
        "yukawa_squared_exact": str(sp.simplify(amplitude * sp.conjugate(amplitude))),
        "hypercharge_solution": {str(key): str(value) for key, value in solution[0].items()},
        "all_symbolic_gates_pass": (
            kernel * psi_left == sp.zeros(6, 1)
            and kernel * psi_right == sp.zeros(6, 1)
            and amplitude == 3 / sp.sqrt(130)
            and solution[0][y_left] == -1
            and solution[0][y_right] == -2
            and solution[0][q] == -1
        ),
    }
    root = Path(__file__).resolve().parents[1]
    output = root / "results" / "independent_symbolic_audit.json"
    output.write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(json.dumps(payload, indent=2, sort_keys=True))
    return 0 if payload["all_symbolic_gates_pass"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
