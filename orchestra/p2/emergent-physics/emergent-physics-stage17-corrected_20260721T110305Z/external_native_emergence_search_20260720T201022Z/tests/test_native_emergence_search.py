from __future__ import annotations

import csv
import importlib.util
import json
import math
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("native_search", ROOT / "source" / "native_emergence_search.py")
MODULE = importlib.util.module_from_spec(SPEC)
assert SPEC.loader is not None
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)


class NativeEmergenceTests(unittest.TestCase):
    def test_exact_L_indices(self) -> None:
        state = MODULE.State.initial()
        found = []
        for index in range(1, 456):
            primitive, _ = state.tick()
            if primitive == "L":
                found.append(index)
        self.assertEqual(found, [15, 45, 103, 220, 455])

    def test_first_L_chain_complex(self) -> None:
        state = MODULE.State.initial()
        states = {0: state.clone()}
        for index in range(1, 16):
            state.tick()
            states[index] = state.clone()
        pre = MODULE.nonzero_support_counts(states[14])
        post = MODULE.nonzero_support_counts(states[15])
        self.assertEqual(pre["cycle_rank"], 45)
        self.assertEqual(pre["nonzero_area_faces"], 0)
        self.assertEqual(post["cycle_rank"], 65)
        self.assertEqual(post["nonzero_area_faces"], 65)
        b1, b2, edges, faces = MODULE.first_l_boundary_matrices(states[15])
        self.assertEqual(int(abs(b1 @ b2).max()), 0)
        self.assertEqual(len(edges), 77)
        self.assertEqual(len(faces), 65)

    def test_B_chart_defect_index(self) -> None:
        for n in [3, 4, 5, 10, 50, 140]:
            result = MODULE.defect_metrics(n, (3.0 - math.sqrt(5.0)) / 2.0)
            self.assertEqual(result["rank"], n - 2)
            self.assertEqual(result["source_kernel"], 2)
            self.assertEqual(result["target_kernel"], 3)
            self.assertEqual(result["chiral_index"], 1)
            self.assertEqual(result["chiral_anticommutator_residual"], 0.0)
            self.assertEqual(result["Q_commutator_residual"], 0.0)

    def test_norm_split(self) -> None:
        state = MODULE.State.initial()
        for _ in range(455):
            before = MODULE.total_norm(state)
            primitive, _ = state.tick()
            delta = MODULE.total_norm(state) - before
            if primitive == "Q":
                self.assertEqual(delta, 0)
            elif primitive == "B":
                self.assertGreater(delta, 0)
            elif primitive == "L":
                self.assertEqual(delta, 1)

    def test_symmetry_tower_results(self) -> None:
        with (ROOT / "results" / "endpoint_symmetry_tower.csv").open() as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual([int(row["SU_minus_block_generator_count"]) for row in rows], [0, 0, 3, 8, 15])
        self.assertEqual(rows[3]["central_generator_singleton_normalized"], "-1;0.333333333333;0.333333333333;0.333333333333")

    def test_area_cadence(self) -> None:
        with (ROOT / "results" / "first_packet_area_oscillation.csv").open() as handle:
            rows = list(csv.DictReader(handle))
        for row in rows[:-1]:
            k = int(row["phase_position_k"])
            faces = int(row["nonzero_area_faces"])
            if k % 2:
                self.assertEqual(faces, 0)
            else:
                self.assertGreater(faces, 0)

    def test_all_gates_pass(self) -> None:
        gates = json.loads((ROOT / "results" / "gate_matrix.json").read_text())
        self.assertTrue(all(gate["status"] == "PASS" for gate in gates))


if __name__ == "__main__":
    unittest.main()
