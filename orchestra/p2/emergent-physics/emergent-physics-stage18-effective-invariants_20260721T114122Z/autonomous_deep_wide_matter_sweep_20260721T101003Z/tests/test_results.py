from __future__ import annotations

import csv
import gzip
import json
import struct
import unittest
from pathlib import Path

import pandas as pd

ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"
EVIDENCE = ROOT / "evidence"


class DeepWideSweepTests(unittest.TestCase):
    def test_preregistration_hash(self):
        import hashlib
        path = ROOT / "preregistration/PREDICTIONS.md"
        expected = (ROOT / "preregistration/PREDICTIONS.sha256").read_text().split()[0]
        self.assertEqual(hashlib.sha256(path.read_bytes()).hexdigest(), expected)
        self.assertEqual(expected, "e804f8ee6dfe9245ca4066eb1de089064322b4a8e4917aae133c06a9b7f37548")

    def test_assembly_overlap(self):
        data = json.loads((EVIDENCE / "ASSEMBLY_OVERLAP_VALIDATION.json").read_text())
        self.assertEqual(data["ticks"], 455)
        self.assertTrue(data["word_match"])
        self.assertTrue(data["all_state_fields_match"])
        self.assertEqual(data["mismatch_count"], 0)

    def test_deep_l_schedule(self):
        with (RESULTS / "l_handoffs.csv").open() as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual(
            [int(row["tick"]) for row in rows],
            [15,45,103,220,455,923,1860,3735,7483,14980,29974],
        )

    def test_retention(self):
        rows = json.loads((EVIDENCE / "retention_checks.json").read_text())
        self.assertTrue(all(row["all_prior_unchanged"] for row in rows))

    def test_exact_layer_binary_header(self):
        with gzip.open(RESULTS / "completed_layers_exact.bin.gz", "rb") as handle:
            self.assertEqual(handle.read(len(b"ORTHAD-LAYERS-v1\0")), b"ORTHAD-LAYERS-v1\0")
            count = struct.unpack(">I", handle.read(4))[0]
        self.assertEqual(count, 11)

    def test_gap_and_radius_scaling(self):
        df = pd.read_csv(RESULTS / "layer_census.csv")
        self.assertLess(df.iloc[-1]["gap_relative_error_pi2"], 0.001)
        deep = df[df["source_dimension"] >= 277]["sqrt_n_radius"]
        self.assertLess(deep.std() / deep.mean(), 0.01)

    def test_relation_density(self):
        df = pd.read_csv(RESULTS / "adjacent_relation_density.csv")
        self.assertLess(df.iloc[-1]["absolute_error"], 5e-4)
        self.assertTrue((df.iloc[2:]["absolute_error"].diff().dropna() < 0).all())

    def test_jm_convergence(self):
        import math
        df = pd.read_csv(RESULTS / "l_handoffs.csv")
        limit = math.log(2) / math.log((1 + math.sqrt(5)) / 2)
        errors = (df["M_over_J"] - limit).abs()
        self.assertTrue((errors.diff().dropna() < 0).all())
        self.assertLess(errors.iloc[-1], 5e-4)

    def test_burden_plaquette(self):
        df = pd.read_csv(RESULTS / "burden_plaquette_census.csv")
        self.assertEqual(len(df), 6118)
        self.assertEqual(int((~df["factor_is_one"]).sum()), 6118)
        self.assertGreater(df["abs_log_defect"].max(), 2.8)

    def test_triplet_capacity_without_separated_binding(self):
        host = pd.read_csv(RESULTS / "endpoint_host_tower.csv")
        self.assertEqual(int(host[host["L_tick"] == 1860].iloc[0]["disjoint_triplet_capacity"]), 2)
        self.assertEqual(int(host.iloc[-1]["disjoint_triplet_capacity"]), 3)
        pairs = pd.read_csv(RESULTS / "disjoint_triplet_pair_census.csv")
        separated = pairs[pairs["hierarchy_gap"] > 0]
        self.assertEqual(int((separated["cross_minus_internal"] < 0).sum()), 0)

    def test_singleton_multiplicity(self):
        host = pd.read_csv(RESULTS / "endpoint_host_tower.csv")
        self.assertEqual(int(host.iloc[-1]["plus_i_singletons"]), 1)
        self.assertEqual(int(host.iloc[-1]["minus_i_block"]), 10)

    def test_prediction_assessment(self):
        data = json.loads((RESULTS / "prediction_evaluation.json").read_text())
        self.assertEqual(data["counts"], {"PASS": 7, "PARTIAL": 2, "FAIL": 1})

    def test_notebook(self):
        data = json.loads((EVIDENCE / "notebook_audit.json").read_text())
        self.assertTrue(data["no_io"])
        self.assertEqual(data["claim_cells"], 13)
        self.assertEqual(data["pass"], 10)
        self.assertEqual(data["fail"], 3)


if __name__ == "__main__":
    unittest.main()
