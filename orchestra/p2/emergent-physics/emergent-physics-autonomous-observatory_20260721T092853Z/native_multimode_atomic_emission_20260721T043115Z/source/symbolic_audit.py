#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import sympy as sp


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    results = root / "results"
    results.mkdir(parents=True, exist_ok=True)

    theta, phi = sp.symbols("theta phi", real=True)
    s_ang = 1 / sp.sqrt(4 * sp.pi)
    pz_ang = sp.sqrt(3 / (4 * sp.pi)) * sp.cos(theta)
    z_direction = sp.cos(theta)
    x_direction = sp.sin(theta) * sp.cos(phi)

    measure = sp.sin(theta)
    ss_z = sp.simplify(sp.integrate(sp.integrate(s_ang * z_direction * s_ang * measure, (phi, 0, 2 * sp.pi)), (theta, 0, sp.pi)))
    spz_z = sp.simplify(sp.integrate(sp.integrate(s_ang * z_direction * pz_ang * measure, (phi, 0, 2 * sp.pi)), (theta, 0, sp.pi)))
    spz_x = sp.simplify(sp.integrate(sp.integrate(s_ang * x_direction * pz_ang * measure, (phi, 0, 2 * sp.pi)), (theta, 0, sp.pi)))

    d1, d2, w1, w2, g11, g12, g21, g22 = sp.symbols(
        "d1 d2 w1 w2 g11 g12 g21 g22", real=True
    )
    p11, p12, p21, p22 = sp.symbols("p11 p12 p21 p22", real=True)
    h = sp.Matrix(
        [
            [d1, 0, g11 * sp.exp(-sp.I * p11), g12 * sp.exp(-sp.I * p12)],
            [0, d2, g21 * sp.exp(-sp.I * p21), g22 * sp.exp(-sp.I * p22)],
            [g11 * sp.exp(sp.I * p11), g21 * sp.exp(sp.I * p21), w1, 0],
            [g12 * sp.exp(sp.I * p12), g22 * sp.exp(sp.I * p22), 0, w2],
        ]
    )
    hermitian_residual = sp.simplify(h - h.conjugate().T)

    delta, coupling, phase = sp.symbols("delta coupling phase", real=True)
    h2 = sp.Matrix(
        [
            [-delta / 2, coupling * sp.exp(-sp.I * phase)],
            [coupling * sp.exp(sp.I * phase), delta / 2],
        ]
    )
    square_residual = sp.simplify(h2 * h2 - (coupling**2 + delta**2 / 4) * sp.eye(2))

    checks = {
        "s_to_s_z_dipole_exact_zero": ss_z == 0,
        "s_to_pz_z_angular_factor": str(spz_z),
        "s_to_pz_z_is_sqrt3_over_3": sp.simplify(spz_z - sp.sqrt(3) / 3) == 0,
        "s_to_pz_x_polarization_exact_zero": spz_x == 0,
        "multimode_star_hamiltonian_hermitian": hermitian_residual == sp.zeros(4),
        "single_mode_exchange_square_identity": square_residual == sp.zeros(2),
    }
    checks["all_pass"] = all(value is True or isinstance(value, str) for key, value in checks.items() if key != "all_pass") and all(
        checks[key] is True
        for key in (
            "s_to_s_z_dipole_exact_zero",
            "s_to_pz_z_is_sqrt3_over_3",
            "s_to_pz_x_polarization_exact_zero",
            "multimode_star_hamiltonian_hermitian",
            "single_mode_exchange_square_identity",
        )
    )

    (results / "symbolic_audit.json").write_text(json.dumps(checks, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(json.dumps(checks, indent=2, sort_keys=True))
    return 0 if checks["all_pass"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
