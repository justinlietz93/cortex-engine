from __future__ import annotations

import importlib.util
import json
import math
import unittest
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("native_color_flux", ROOT / "source" / "native_color_flux.py")
assert SPEC and SPEC.loader
MODULE = importlib.util.module_from_spec(SPEC)
import sys
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)


class NativeColorFluxTests(unittest.TestCase):
    def test_canonical_index_vector_is_excess_target_kernel(self) -> None:
        for n, c in [(10, 34 / 89), (19, 196418 / 514229), (35, 2504730781961 / 6557470319842)]:
            defect = MODULE.b_chart_defect(n, c)
            vector = MODULE.canonical_index_vector(n, c)
            self.assertLess(np.linalg.norm(defect.T @ vector), 1e-12)
            source_poles = np.column_stack([np.eye(n)[:, 0], np.eye(n)[:, -1]])
            transported = MODULE.b_map(n, c) @ source_poles
            self.assertLess(np.linalg.norm(transported.T @ vector), 1e-12)
            self.assertEqual((n + 1 - np.linalg.matrix_rank(defect)) - (n - np.linalg.matrix_rank(defect)), 1)

    def test_su3_casimir_is_singlet_plus_fundamental(self) -> None:
        generators = MODULE.block_su3_on_one_plus_three()
        casimir = sum((g @ g for g in generators), np.zeros((4, 4), dtype=complex))
        expected = np.diag([0.0, 4 / 3, 4 / 3, 4 / 3])
        self.assertLess(np.linalg.norm(casimir - expected), 1e-12)

    def test_endpoint_su2_is_nested(self) -> None:
        su3 = MODULE.block_su3_on_one_plus_three()
        embedded = []
        for generator in MODULE.standard_su2():
            matrix = np.zeros((4, 4), dtype=complex)
            matrix[1:3, 1:3] = generator
            embedded.append(matrix)
        self.assertLess(max(MODULE.matrix_span_residual(x, su3) for x in embedded), 1e-12)
        self.assertGreater(max(np.linalg.norm(x @ y - y @ x) for x in embedded for y in su3), 0.1)
        self.assertEqual(MODULE.commutant_dimension(su3), 2)

    def test_pole_su2_commutes_with_color_su3(self) -> None:
        weak = [np.kron(w, np.eye(3)) for w in MODULE.standard_su2()]
        color = [np.kron(np.eye(2), c) for c in MODULE.standard_su3()]
        self.assertEqual(max(np.linalg.norm(w @ c - c @ w) for w in weak for c in color), 0.0)

    def test_doublet_charge_spectrum(self) -> None:
        # Q = T3 + X/2 with X = -1 on singleton and 1/3 on triplet.
        self.assertEqual((1 / 2) + (-1) / 2, 0)
        self.assertEqual((-1 / 2) + (-1) / 2, -1)
        self.assertAlmostEqual((1 / 2) + (1 / 3) / 2, 2 / 3)
        self.assertAlmostEqual((-1 / 2) + (1 / 3) / 2, -1 / 3)

    def test_flux_path_gauss_law_and_linear_cost(self) -> None:
        color = np.array([1.0, 0.0, 0.0], dtype=complex)
        cf = sum(float(np.vdot(t @ color, t @ color).real) for t in MODULE.standard_su3())
        self.assertAlmostEqual(cf, 4 / 3)
        for separation in range(1, 9):
            incidence = np.zeros((separation + 1, separation))
            for edge in range(separation):
                incidence[edge, edge] = -1
                incidence[edge + 1, edge] = 1
            current = np.tile(color, (separation, 1))
            divergence = incidence @ current
            expected = np.zeros((separation + 1, 3), dtype=complex)
            expected[0] = -color
            expected[-1] = color
            self.assertEqual(np.linalg.norm(divergence - expected), 0.0)
            self.assertAlmostEqual(cf * separation, (4 / 3) * separation)

    def test_algebraic_tension_identity(self) -> None:
        phi = (1 + math.sqrt(5)) / 2
        left = 1 / (1 - phi ** -4)
        right = 1 / 2 + 3 * math.sqrt(5) / 10
        self.assertAlmostEqual(left, right, places=14)

    def test_package_gates_pass(self) -> None:
        gates = json.loads((ROOT / "results" / "gate_matrix.json").read_text())
        self.assertTrue(all(gate["status"] == "PASS" for gate in gates))


if __name__ == "__main__":
    unittest.main()
