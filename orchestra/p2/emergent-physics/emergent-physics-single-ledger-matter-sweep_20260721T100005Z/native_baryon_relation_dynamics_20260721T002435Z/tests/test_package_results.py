from __future__ import annotations

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class PackageResultsTests(unittest.TestCase):
    def read(self, name: str):
        return json.loads((ROOT / "results" / name).read_text(encoding="utf-8"))

    def test_all_gates_pass(self) -> None:
        gates = self.read("gate_matrix.json")
        self.assertEqual(len(gates), 8)
        self.assertTrue(all(g.get("pass", g.get("status", False)) for g in gates.values()))

    def test_summary(self) -> None:
        summary = self.read("summary.json")
        self.assertEqual(summary["gates_passed"], 8)
        self.assertEqual(summary["gates_total"], 8)
        self.assertEqual(summary["combined_ground_dimension"], 1)
        self.assertFalse(summary["cortex_engine_modified"])

    def test_symbolic_audit(self) -> None:
        audit = self.read("independent_symbolic_audit.json")
        self.assertTrue(audit["status"])
        self.assertEqual(audit["color_singlet_kernel_dimension"], 1)
        self.assertEqual(audit["baryon_pair_correlations"], ["-2/3", "-2/3", "-2/3"])

    def test_figures_folder(self) -> None:
        figures = sorted((ROOT / "figures").glob("*.png"))
        self.assertGreaterEqual(len(figures), 7)
        self.assertTrue(all(p.stat().st_size > 10000 for p in figures))

    def test_history_snapshots(self) -> None:
        hashes = self.read("../evidence/UPSTREAM_SNAPSHOT_HASHES.json")
        self.assertGreaterEqual(len(hashes), 11)


if __name__ == "__main__":
    unittest.main()
