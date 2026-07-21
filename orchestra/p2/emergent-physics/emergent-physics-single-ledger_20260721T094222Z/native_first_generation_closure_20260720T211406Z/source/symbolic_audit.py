#!/usr/bin/env python3
from __future__ import annotations

import importlib.util
import json
import sys
from pathlib import Path

import sympy as sp

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("closure", ROOT / "source" / "native_first_generation_closure.py")
if SPEC is None or SPEC.loader is None:
    raise RuntimeError("module load failed")
MODULE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)

weights = MODULE.exact_weight_solution()
charges = MODULE.exact_charge_spectrum(weights)
yukawa = MODULE.exact_yukawa_residuals(weights)
anomalies = MODULE.exact_anomalies(MODULE.first_generation_fields(False))
couplings = MODULE.exact_native_unit_normal_couplings()

checks = {
    "weights": {key: str(value) for key, value in weights.items()},
    "charges": {key: str(value) for key, value in charges.items()},
    "yukawa_residuals": {key: str(value) for key, value in yukawa.items()},
    "anomalies": {key: str(value) for key, value in anomalies.items()},
    "unit_normal_coupling": str(couplings["y_e_unit_normal"]),
    "unit_normal_squared": str(sp.simplify(couplings["y_e_unit_normal"] ** 2)),
    "all_symbolic_checks_pass": (
        all(value == 0 for value in yukawa.values())
        and all(anomalies[key] == 0 for key in ["SU3^3", "SU3^2_U1", "SU2^2_U1", "U1^3", "gravity^2_U1", "SU2_global_doublet_parity"])
        and couplings["y_e_unit_normal"] == sp.Rational(3) / sp.sqrt(130)
    ),
}
(ROOT / "results" / "independent_symbolic_audit.json").write_text(json.dumps(checks, indent=2, sort_keys=True) + "\n", encoding="utf-8")
print(json.dumps(checks, indent=2, sort_keys=True))
