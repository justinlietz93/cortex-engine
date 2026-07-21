from __future__ import annotations

import csv
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class PackageResultsTests(unittest.TestCase):
    def test_independent_symbolic_audit(self) -> None:
        payload = json.loads((ROOT / "results" / "independent_symbolic_audit.json").read_text(encoding="utf-8"))
        self.assertTrue(payload["all_symbolic_gates_pass"])
        self.assertEqual(payload["hypercharge_solution"], {"Y_L": "-1", "Y_R": "-2", "q": "-1"})
        self.assertEqual(payload["yukawa_squared_exact"], "9/130")

    def test_rephase_trials(self) -> None:
        with (ROOT / "results" / "rephase_invariance.csv").open(newline="", encoding="utf-8") as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual(len(rows), 512)
        self.assertLess(max(float(row["absolute_drift"]) for row in rows), 1e-14)

    def test_figures_present(self) -> None:
        figures = sorted((ROOT / "figures").glob("*.png"))
        self.assertEqual(len(figures), 5)
        self.assertTrue(all(path.stat().st_size > 20_000 for path in figures))

    def test_no_tick_as_time(self) -> None:
        summary = json.loads((ROOT / "results" / "summary.json").read_text(encoding="utf-8"))
        self.assertTrue(summary["causal_index_is_not_physical_time"])


if __name__ == "__main__":
    unittest.main()
