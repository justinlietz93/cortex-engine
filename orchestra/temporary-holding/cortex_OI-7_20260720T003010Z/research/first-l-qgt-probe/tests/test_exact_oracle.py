#!/usr/bin/env python3
from __future__ import annotations

import importlib.util
import math
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("first_l_qgt_oracle", ROOT / "exact_oracle.py")
if SPEC is None or SPEC.loader is None:
    raise RuntimeError("unable to load exact oracle")
MODULE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)


class ExactOracleTests(unittest.TestCase):
    def state_at(self, ticks: int):
        state = MODULE.ExactOrthadState.initial()
        for _ in range(ticks):
            state.tick()
        return state

    def test_accepted_prefix_and_first_l(self):
        state = self.state_at(15)
        self.assertEqual(state.word, "BQQBBBQBQBBQBBL")
        self.assertEqual((state.domain, state.u, state.v), (1, 55, 89))
        self.assertEqual((state.quarter_turns, state.k, state.j), (5, 0, 7))
        self.assertEqual([len(layer) for layer in state.layers], [11, 2])
        self.assertEqual(state.completed[0][1].exact_text(), "1/4895i")
        self.assertEqual(state.completed[0][9].exact_text(), "1/2i")
        self.assertEqual(state.completed[0][10].exact_text(), "1i")

    def test_relation_counts_match_dual_directed_cross_structure(self):
        state = self.state_at(15)
        self.assertEqual(len(MODULE.primary_relation_field(state)), 100)
        state.tick()
        self.assertEqual(len(MODULE.primary_relation_field(state)), 124)

    def test_first_l_rank_and_area_transition(self):
        before = self.state_at(14)
        after = before.clone()
        self.assertEqual(after.tick(), "L")
        before_metrics = MODULE.geometry_metrics(before)
        after_metrics = MODULE.geometry_metrics(after)
        self.assertEqual(before_metrics["relation_rank"], 1)
        self.assertEqual(after_metrics["relation_rank"], 2)
        self.assertEqual(after_metrics["max_abs_doubled_area_exact"], "1")
        self.assertGreater(after_metrics["nonzero_triangle_count"], 0)

    def test_pre_l_q_is_projectively_vertical(self):
        state = self.state_at(1)
        before = MODULE.primary_relation_field(state)
        self.assertEqual(state.tick(), "Q")
        after = MODULE.primary_relation_field(state)
        metric = MODULE.compare_relation_fields(before, after)
        self.assertTrue(metric["comparable"])
        self.assertLess(float(metric["chordal_distance"]), 1e-12)
        self.assertLess(float(metric["aligned_residual_ratio"]), 1e-24)

    def test_first_post_l_q_is_projectively_nontrivial(self):
        state = self.state_at(15)
        self.assertEqual(state.tick(), "B")
        before = MODULE.primary_relation_field(state)
        self.assertEqual(state.tick(), "Q")
        after = MODULE.primary_relation_field(state)
        metric = MODULE.compare_relation_fields(before, after)
        self.assertTrue(metric["comparable"])
        self.assertGreater(float(metric["chordal_distance"]), 0.5)
        self.assertGreater(float(metric["cross_fraction"]), 0.6)

    def test_first_l_qgt_candidate_is_positive_and_curved(self):
        first_l = self.state_at(15)
        post_l_b = first_l.clone()
        self.assertEqual(post_l_b.tick(), "B")
        qgt = MODULE.qgt_candidate(first_l, post_l_b)
        self.assertEqual(qgt["c_exact"], "55/144")
        self.assertGreater(float(qgt["g_cc"]), 0.0)
        self.assertGreater(float(qgt["g_phiphi"]), 0.0)
        self.assertGreater(float(qgt["det_g"]), 0.0)
        self.assertFalse(math.isclose(float(qgt["omega_cphi"]), 0.0, abs_tol=1e-12))

    def test_second_and_third_l_checkpoints(self):
        second = self.state_at(45)
        self.assertEqual(second.domain, 2)
        self.assertEqual([len(layer) for layer in second.layers], [11, 20, 2])
        third = self.state_at(103)
        self.assertEqual(third.domain, 3)
        self.assertEqual([len(layer) for layer in third.layers], [11, 20, 36, 2])


if __name__ == "__main__":
    unittest.main()
