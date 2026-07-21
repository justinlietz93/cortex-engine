from __future__ import annotations

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class PackageResultTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.summary = json.loads((ROOT / "results" / "summary.json").read_text())
        cls.gates = json.loads((ROOT / "results" / "gate_matrix.json").read_text())
        cls.symbolic = json.loads((ROOT / "results" / "symbolic_audit.json").read_text())

    def test_all_research_gates_pass(self) -> None:
        self.assertTrue(self.summary["all_gates_pass"])
        self.assertTrue(self.gates["all_pass"])
        self.assertEqual(len(self.gates["gates"]), 11)

    def test_spontaneous_emission_is_near_complete_at_L(self) -> None:
        emission = self.summary["multimode_emission"]
        self.assertEqual(emission["initial_field_probability"], 0.0)
        self.assertGreater(emission["field_probability_at_L"], 0.998)
        self.assertEqual(emission["dominant_harmonic_at_L"], 25)

    def test_conservation_residuals(self) -> None:
        conservation = self.summary["conservation"]
        self.assertLess(conservation["max_norm_residual"], 1e-12)
        self.assertLess(conservation["max_energy_residual"], 1e-15)

    def test_symbolic_audit(self) -> None:
        self.assertTrue(self.symbolic["all_pass"])

    def test_required_figures_exist(self) -> None:
        figures = sorted((ROOT / "figures").glob("*.png"))
        self.assertEqual(len(figures), 8)
        self.assertTrue(all(path.stat().st_size > 10_000 for path in figures))


if __name__ == "__main__":
    unittest.main()
