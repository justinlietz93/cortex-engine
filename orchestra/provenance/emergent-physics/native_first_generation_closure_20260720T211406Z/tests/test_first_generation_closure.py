from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import sympy as sp

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("native_first_generation_closure", ROOT / "source" / "native_first_generation_closure.py")
assert SPEC is not None and SPEC.loader is not None
MODULE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)


def test_unique_native_weights() -> None:
    weights = MODULE.exact_weight_solution()
    assert weights == {
        "X_L": sp.Rational(-1),
        "X_Q": sp.Rational(1, 3),
        "X_Phi": sp.Rational(1),
        "X_eR": sp.Rational(-2),
        "X_dR": sp.Rational(-2, 3),
        "X_uR": sp.Rational(4, 3),
        "X_nuR": sp.Rational(0),
    }


def test_complete_charge_spectrum() -> None:
    charges = MODULE.exact_charge_spectrum(MODULE.exact_weight_solution())
    assert charges == {
        "nu_L": 0,
        "e_L": -1,
        "u_L": sp.Rational(2, 3),
        "d_L": sp.Rational(-1, 3),
        "e_R": -1,
        "d_R": sp.Rational(-1, 3),
        "u_R": sp.Rational(2, 3),
        "nu_R_optional": 0,
    }


def test_all_yukawa_weight_residuals_zero() -> None:
    residuals = MODULE.exact_yukawa_residuals(MODULE.exact_weight_solution())
    assert residuals
    assert all(value == 0 for value in residuals.values())


def test_all_local_anomalies_cancel() -> None:
    anomalies = MODULE.exact_anomalies(MODULE.first_generation_fields(False))
    for key in ["SU3^3", "SU3^2_U1", "SU2^2_U1", "U1^3", "gravity^2_U1"]:
        assert anomalies[key] == 0


def test_global_su2_parity_even() -> None:
    anomalies = MODULE.exact_anomalies(MODULE.first_generation_fields(False))
    assert anomalies["SU2_global_doublet_count"] == 4
    assert anomalies["SU2_global_doublet_parity"] == 0


def test_optional_neutrino_is_anomaly_neutral() -> None:
    without = MODULE.exact_anomalies(MODULE.first_generation_fields(False))
    with_neutrino = MODULE.exact_anomalies(MODULE.first_generation_fields(True))
    assert without == with_neutrino


def test_native_unit_normal_baseline_exact() -> None:
    couplings = MODULE.exact_native_unit_normal_couplings()
    expected = sp.Rational(3) / sp.sqrt(130)
    assert couplings["y_e_unit_normal"] == expected
    assert couplings["y_d_unit_normal"] == expected
    assert couplings["y_u_unit_normal"] == expected
    assert couplings["y_squared"] == sp.Rational(9, 130)


def test_color_independence_exact() -> None:
    couplings = MODULE.exact_native_unit_normal_couplings()
    assert couplings["color_amplitude_1"] == couplings["color_amplitude_2"]
    assert couplings["color_amplitude_1"] == couplings["color_amplitude_3"]
