from __future__ import annotations

import csv
import json
from pathlib import Path
import unittest

PACKAGE = Path(__file__).resolve().parents[1]


class PackageResultTests(unittest.TestCase):
    def test_all_gates_pass(self) -> None:
        gates = json.loads((PACKAGE / "results" / "gate_matrix.json").read_text())
        self.assertEqual(len(gates), 10)
        self.assertTrue(all(value.get("pass", value.get("status", False)) for value in gates.values()))

    def test_handoffs_exact(self) -> None:
        with (PACKAGE / "results" / "whole_baryon_handoff.csv").open(newline="") as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual([int(row["l_causal_index"]) for row in rows], [455, 923, 1860, 3735])
        self.assertTrue(all(row["internal_state_byte_exact"] == "True" for row in rows))
        self.assertTrue(all(row["retained_host_byte_exact"] == "True" for row in rows))
        self.assertTrue(all(row["handoff_energy_drift_exact"] == "0" for row in rows))

    def test_baryon_mass_and_dispersion(self) -> None:
        cert = json.loads((PACKAGE / "results" / "baryon_mass_and_dispersion_certificate.json").read_text())
        self.assertGreater(cert["baryon_rest_mass"], 0.9)
        self.assertGreater(cert["confinement_rest_energy"], 0.1)
        self.assertEqual(cert["gamma_beta_anticommutator_residual"], 0.0)

    def test_hydrogen_bound(self) -> None:
        spectrum = json.loads((PACKAGE / "results" / "native_hydrogen_spectrum.json").read_text())
        self.assertEqual(spectrum["constituents"]["total_charge"], 0)
        self.assertEqual(spectrum["constituents"]["charge_product"], -1)
        self.assertLess(spectrum["one_s_binding_energy"], 0.0)
        self.assertGreater(spectrum["same_sign_ground_energy"], 0.0)
        self.assertGreater(spectrum["neutral_coupling_ground_energy"], 0.0)

    def test_figures_present(self) -> None:
        figures = sorted((PACKAGE / "figures").glob("*.png"))
        self.assertEqual(len(figures), 7)
        self.assertTrue(all(path.stat().st_size > 20_000 for path in figures))

    def test_history_snapshots(self) -> None:
        ledger = json.loads((PACKAGE / "evidence" / "UPSTREAM_SNAPSHOT_HASHES.json").read_text())
        self.assertGreaterEqual(len(ledger), 12)
        self.assertTrue(any("12_baryon_relation_dynamics" in path for path in ledger))


if __name__ == "__main__":
    unittest.main()
