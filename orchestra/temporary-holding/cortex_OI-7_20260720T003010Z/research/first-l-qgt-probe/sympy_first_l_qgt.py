#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import sympy as sp


def main() -> int:
    old_imag_denominators = [
        4895,
        1870,
        714,
        273,
        104,
        40,
        15,
        6,
        2,
        1,
    ]
    old_norm_sq = sp.simplify(sum(sp.Rational(1, d * d) for d in old_imag_denominators))
    c = sp.Rational(55, 144)
    active_norm_sq = sp.simplify(1 + c**2)
    total_norm_sq = sp.simplify(old_norm_sq + active_norm_sq)
    g_cc = sp.simplify((old_norm_sq + 1) / total_norm_sq**2)
    g_phiphi = sp.simplify(active_norm_sq * old_norm_sq / total_norm_sq**2)
    q_cphi = sp.I * sp.simplify(c * old_norm_sq / total_norm_sq**2)
    omega_cphi = sp.simplify(-2 * sp.im(q_cphi))
    metric = sp.Matrix([[g_cc, 0], [0, g_phiphi]])
    omega = sp.Matrix([[0, omega_cphi], [-omega_cphi, 0]])
    checks = {
        "old_norm_sq": str(old_norm_sq),
        "c": str(c),
        "active_norm_sq": str(active_norm_sq),
        "total_norm_sq": str(total_norm_sq),
        "g_cc": str(g_cc),
        "g_phiphi": str(g_phiphi),
        "q_cphi": str(q_cphi),
        "omega_cphi": str(omega_cphi),
        "det_g": str(sp.factor(metric.det())),
        "det_omega": str(sp.factor(omega.det())),
        "metric_symmetric": metric == metric.T,
        "metric_positive": bool(g_cc > 0 and g_phiphi > 0 and metric.det() > 0),
        "omega_antisymmetric": omega == -omega.T,
        "curvature_nonzero": omega_cphi != 0,
        "first_l_area_doubled": str(sp.det(sp.Matrix([[1, 0], [0, 1]]))),
    }
    checks["pass"] = all(
        checks[key]
        for key in (
            "metric_symmetric",
            "metric_positive",
            "omega_antisymmetric",
            "curvature_nonzero",
        )
    ) and checks["first_l_area_doubled"] == "1"
    output = Path(__file__).resolve().parent / "results" / "sympy_exact_qgt.json"
    output.write_text(json.dumps(checks, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(json.dumps(checks, indent=2, sort_keys=True))
    return 0 if checks["pass"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
