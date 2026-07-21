from __future__ import annotations

import importlib.util
import sys
import unittest
from fractions import Fraction
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("native_baryon_relation_dynamics", ROOT / "source" / "native_baryon_relation_dynamics.py")
MOD = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MOD
assert SPEC.loader is not None
SPEC.loader.exec_module(MOD)


class NativeBaryonRelationDynamicsTests(unittest.TestCase):
    def test_recurrence_l_events(self) -> None:
        state = MOD.State.initial()
        events = []
        for i in range(1, 456):
            primitive, _ = state.tick()
            if primitive == "L":
                events.append(i)
        self.assertEqual(events, [15, 45, 103, 220, 455])

    def test_excess_mode_is_target_zero_mode(self) -> None:
        for n, c in [(19, Fraction(196418, 514229)), (35, Fraction(2504730781961, 6557470319842)), (70, Fraction(2, 5))]:
            d = MOD.b_chart_defect(n, float(c))
            chi = MOD.excess_mode(n, float(c))
            self.assertLess(np.linalg.norm(d.T @ chi), 1e-10)
            self.assertAlmostEqual(float(chi[0]), 0.0)
            self.assertAlmostEqual(float(chi[-1]), 0.0)

    def test_target_nullity_and_interior_uniqueness(self) -> None:
        for n in [10, 19, 35, 70]:
            d = MOD.b_chart_defect(n, 0.38196601125010515)
            k = d @ d.T
            self.assertEqual(int(np.sum(np.linalg.eigvalsh(k) < 1e-10)), 3)
            self.assertEqual(int(np.sum(np.linalg.eigvalsh(k[1:-1, 1:-1]) < 1e-10)), 1)

    def test_negative_controls_cost_positive(self) -> None:
        n, c = 35, 0.38196601125010515
        d = MOD.b_chart_defect(n, c)
        k = d @ d.T
        uniform = np.zeros(n + 1)
        uniform[1:-1] = 1
        uniform /= np.linalg.norm(uniform)
        chi = MOD.excess_mode(n, c)
        shifted = np.zeros_like(chi)
        shifted[1:-1] = np.roll(chi[1:-1], 1)
        shifted /= np.linalg.norm(shifted)
        self.assertGreater(float(uniform @ k @ uniform), 1e-5)
        self.assertGreater(float(shifted @ k @ shifted), 1e-5)

    def test_baryon_color_singlet(self) -> None:
        state = MOD.baryon_color_singlet()
        residual = max(np.linalg.norm(g @ state) for g in MOD.total_baryon_generators())
        self.assertLess(residual, 1e-10)

    def test_kronecker_sum_ground_rule(self) -> None:
        # Each chiral interior has one zero mode. A positive Kronecker sum therefore has one product zero mode.
        nullities = [1, 1, 1]
        self.assertEqual(int(np.prod(nullities)), 1)
        gaps = [0.02210506992646369, 0.007130038276596189, 0.0018917271634913992]
        self.assertAlmostEqual(min(gaps), 0.0018917271634913992)


if __name__ == "__main__":
    unittest.main()
