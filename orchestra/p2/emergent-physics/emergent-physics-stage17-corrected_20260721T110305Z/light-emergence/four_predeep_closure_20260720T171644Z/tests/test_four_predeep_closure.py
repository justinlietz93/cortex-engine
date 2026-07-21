#!/usr/bin/env python3
from __future__ import annotations

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SUMMARY = json.loads((ROOT / "results" / "summary.json").read_text(encoding="utf-8"))


class FourClosureTests(unittest.TestCase):
    def test_every_gate_passes(self):
        self.assertTrue(SUMMARY["all_gates_pass"])
        self.assertTrue(all(SUMMARY["gates"].values()))

    def test_runtime_anchor_is_exact(self):
        self.assertEqual(SUMMARY["runtime_anchor"]["L_indices"], [15, 45, 103, 220])
        self.assertEqual(
            SUMMARY["runtime_anchor"]["OI7_5_final_fingerprint"],
            "d5ffc5daffb55e5e629667195da572e1877052b5edc4b6f9d7d20cc6389659f1",
        )
        self.assertTrue(SUMMARY["runtime_anchor"]["causal_index_is_not_physical_time"])

    def test_charge_and_coulomb(self):
        check = SUMMARY["check2_charge_coulomb"]
        self.assertAlmostEqual(check["measured_electromagnetic_charge"], -1.0, places=12)
        self.assertGreater(check["coulomb_R2"], 0.995)
        self.assertLess(check["yukawa_fitted_mass"], 1e-5)

    def test_doublet_and_mass(self):
        check = SUMMARY["check3_electroweak_mass"]
        self.assertEqual(check["doublet_charges"], [0.0, -1.0])
        self.assertEqual(check["matter_mass_eigenvalues"], [-1.0, 0.0, 1.0])
        self.assertAlmostEqual(check["sin2_theta_EW"], 34.0 / 147.0)

    def test_exchange_and_photon(self):
        check = SUMMARY["check4_exchange_photon_event"]
        self.assertAlmostEqual(check["exchange_phase"][0], -1.0)
        self.assertEqual(check["pauli_same_mode_norm"], 0.0)
        self.assertGreater(check["first_packet_event"]["max_absorption_probability"], 0.1)
        self.assertAlmostEqual(
            check["absorption_probability_at_peak"],
            check["emission_probability_at_peak"],
            places=12,
        )
        self.assertEqual(check["neutral_absorption_probability"], 0.0)


if __name__ == "__main__":
    unittest.main()
