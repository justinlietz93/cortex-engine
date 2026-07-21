#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path
import sympy as sp


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    results = package / "results"

    p, M, me, mb, alpha = sp.symbols("p M m_e m_B alpha", positive=True, real=True)
    sx = sp.Matrix([[0, 1], [1, 0]])
    sz = sp.Matrix([[1, 0], [0, -1]])
    identity = sp.eye(2)
    anticommutator = sp.simplify(sx * sz + sz * sx)
    h = p * sz + M * sx
    mass_shell = sp.simplify(h * h - (p**2 + M**2) * identity)

    mu = sp.simplify(me * mb / (me + mb))
    e1 = sp.simplify(-mu * alpha**2 / 2)
    e2 = sp.simplify(-mu * alpha**2 / 8)
    transition = sp.simplify(e2 - e1)
    charge_total = sp.Rational(2, 3) + sp.Rational(2, 3) - sp.Rational(1, 3) - 1
    charge_product = sp.Integer(1) * sp.Integer(-1)

    # Independent exact B/chart excess-mode checks across a symbolic family.
    c = sp.symbols("c", real=True)
    bchart_rows = []
    for n in range(3, 13):
        Rn = sp.zeros(n, n)
        Rnp = sp.zeros(n + 1, n + 1)
        for i in range(n):
            Rn[i, n - 1 - i] = 1
        for i in range(n + 1):
            Rnp[i, n - i] = 1
        S = sp.zeros(n + 1, n)
        S[0, 0] = 1
        S[1, 1] = c
        for j in range(1, n):
            S[j + 1, j] = 1
        D = Rnp * S - S * Rn
        chi = sp.zeros(n + 1, 1)
        chi[1] = 1
        for i in range(2, n - 1):
            chi[i] = 1 - c
        chi[n - 1] = 1
        residual = sp.simplify(D.T * chi)
        bchart_rows.append({
            "n": n,
            "residual_zero": residual == sp.zeros(n, 1),
            "generic_rank_at_c_2_5": int(D.subs(c, sp.Rational(2, 5)).rank()),
            "source_nullity": n - int(D.subs(c, sp.Rational(2, 5)).rank()),
            "target_nullity": n + 1 - int(D.subs(c, sp.Rational(2, 5)).rank()),
        })

    audit = {
        "gamma_normal_anticommutator_exact_zero": anticommutator == sp.zeros(2, 2),
        "whole_particle_mass_shell_exact_zero": mass_shell == sp.zeros(2, 2),
        "reduced_mass": str(mu),
        "coulomb_1s_energy": str(e1),
        "coulomb_n2_energy": str(e2),
        "coulomb_1s_to_n2_gap": str(transition),
        "uud_plus_e_charge_exact": str(charge_total),
        "baryon_electron_charge_product": str(charge_product),
        "bchart_family": bchart_rows,
        "all_bchart_residuals_zero": all(row["residual_zero"] for row in bchart_rows),
        "all_bchart_indices_one": all(row["source_nullity"] == 2 and row["target_nullity"] == 3 for row in bchart_rows),
    }
    if not all([
        audit["gamma_normal_anticommutator_exact_zero"],
        audit["whole_particle_mass_shell_exact_zero"],
        audit["uud_plus_e_charge_exact"] == "0",
        audit["baryon_electron_charge_product"] == "-1",
        audit["all_bchart_residuals_zero"],
        audit["all_bchart_indices_one"],
    ]):
        raise AssertionError(audit)
    (results / "independent_symbolic_audit.json").write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(json.dumps(audit, indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
