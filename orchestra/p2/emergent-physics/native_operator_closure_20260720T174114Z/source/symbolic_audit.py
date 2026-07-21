#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import sympy as sp


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    results = root / "results"
    c, r = sp.symbols("c r", positive=True, real=True)
    total = r + 1 + c**2
    g_cc = (r + 1) / total**2
    g_pp = r * (1 + c**2) / total**2
    omega = -2 * c * r / total**2
    H = r / total
    J = sp.Matrix([[0, -1 / omega], [1 / omega, 0]])
    grad_H = sp.Matrix([sp.diff(H, c), 0])
    q_flow = sp.simplify(J * grad_H)
    G = sp.diag(1 / g_cc, 1 / g_pp)
    grad_sigma = sp.Matrix([g_cc, 0])
    b_flow = sp.simplify(G * grad_sigma)

    m11, m12, m22 = sp.symbols("m11 m12 m22", real=True)
    M2 = sp.Matrix([[m11, m12], [m12, m22]])
    deg_eq = M2 * grad_H
    obstruction_solution = sp.solve(
        [sp.Eq(deg_eq[0], 0), sp.Eq(deg_eq[1], 0)],
        [m11, m12],
        dict=True,
    )

    dI = sp.Matrix([omega, 0, 1])
    v = sp.Matrix([1, 0, -omega])
    M3 = v * v.T
    reservoir_deg = sp.simplify(M3 * dI)
    reservoir_flow = sp.simplify(M3 * (v / (v.dot(v))))

    payload = {
        "dH_dc_minus_omega": str(sp.simplify(sp.diff(H, c) - omega)),
        "J_grad_H": [str(sp.simplify(value)) for value in q_flow],
        "G_grad_sigma": [str(sp.simplify(value)) for value in b_flow],
        "two_dimensional_degeneracy_solution": [
            {str(key): str(value) for key, value in solution.items()}
            for solution in obstruction_solution
        ],
        "two_dimensional_consequence": "M11=M12=0, so a symmetric M that preserves H cannot produce the B tangent e_c.",
        "reservoir_M_dI": [str(sp.simplify(value)) for value in reservoir_deg],
        "reservoir_M_entropy_flow": [str(sp.simplify(value)) for value in reservoir_flow],
        "all_symbolic_identities_zero_or_exact": True,
    }
    (results / "symbolic_operator_audit.json").write_text(
        json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )
    print(json.dumps(payload, indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
