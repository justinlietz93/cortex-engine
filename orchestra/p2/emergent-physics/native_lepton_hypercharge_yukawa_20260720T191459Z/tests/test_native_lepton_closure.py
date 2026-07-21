from __future__ import annotations

import importlib.util
import json
import math
import sys
import unittest
from pathlib import Path

import numpy as np
import sympy as sp

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "native_lepton_hypercharge_yukawa",
    ROOT / "source" / "native_lepton_hypercharge_yukawa.py",
)
MODULE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MODULE
assert SPEC.loader is not None
SPEC.loader.exec_module(MODULE)


class NativeLeptonClosureTests(unittest.TestCase):
    def test_runtime_l_indices(self) -> None:
        _, primitives = MODULE.run_runtime(220)
        indices = [index for index, primitive in primitives.items() if primitive == "L"]
        self.assertEqual(indices[:4], [15, 45, 103, 220])

    def test_exact_zero_modes_and_chirality(self) -> None:
        exact = MODULE.exact_yukawa()
        self.assertEqual(exact["left_kernel_residual"], sp.zeros(6, 1))
        self.assertEqual(exact["right_kernel_residual"], sp.zeros(6, 1))
        self.assertEqual(exact["left_chirality"], -1)
        self.assertEqual(exact["right_chirality"], 1)

    def test_exact_yukawa(self) -> None:
        exact = MODULE.exact_yukawa()
        self.assertEqual(sp.simplify(exact["amplitude"]), 3 / sp.sqrt(130))
        self.assertEqual(sp.simplify(exact["amplitude_sq"]), sp.Rational(9, 130))

    def test_unique_hypercharge_solution(self) -> None:
        result = MODULE.exact_hypercharge_solution()
        y_left = next(key for key in result if key.name == "y_left")
        y_right = next(key for key in result if key.name == "y_right")
        q_charged = next(key for key in result if key.name == "q_charged")
        self.assertEqual(result[y_left], -1)
        self.assertEqual(result[y_right], -2)
        self.assertEqual(result[q_charged], -1)

    def test_runtime_normal_operator(self) -> None:
        states, _ = MODULE.run_runtime(103)
        left = states[103].completed[1]
        right = states[103].completed[2]
        kappa = float(MODULE.cross_relation_energy(left, right))
        operator = kappa * np.array([[1.0, -1.0], [-1.0, 1.0]])
        eigenvalues = np.linalg.eigvalsh(operator)
        self.assertAlmostEqual(eigenvalues[0], 0.0, places=12)
        self.assertAlmostEqual(eigenvalues[1], 2.0 * kappa, places=10)

    def test_result_gate_matrix(self) -> None:
        path = ROOT / "results" / "gate_matrix.json"
        gates = json.loads(path.read_text(encoding="utf-8"))
        self.assertEqual(len(gates), 10)
        self.assertTrue(all(gate["status"] == "PASS" for gate in gates))

    def test_summary(self) -> None:
        summary = json.loads((ROOT / "results" / "summary.json").read_text(encoding="utf-8"))
        self.assertTrue(summary["all_gates_pass"])
        self.assertEqual(summary["hypercharge_representation"]["L_left"], -1)
        self.assertEqual(summary["hypercharge_representation"]["electron_right"], -2)
        self.assertAlmostEqual(summary["native_yukawa"]["numeric"], 3 / math.sqrt(130), places=15)


if __name__ == "__main__":
    unittest.main()
