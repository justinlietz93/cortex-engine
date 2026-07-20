#!/usr/bin/env python3
from __future__ import annotations

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PACKAGE_ROOT = ROOT.parents[1]
RUST_PROBE = (
    PACKAGE_ROOT
    / "orthad-engine"
    / "crates"
    / "orthad-core"
    / "examples"
    / "oi7_first_l_qgt_probe.rs"
)


class PackageBoundaryTests(unittest.TestCase):
    def test_actual_engine_probe_cannot_choose_a_primitive(self):
        source = RUST_PROBE.read_text(encoding="utf-8")
        self.assertIn("state.tick(&mut workspace)", source)
        self.assertNotIn("tick(Primitive::", source)
        self.assertNotIn("std::time", source)
        self.assertNotIn("Instant::", source)

    def test_notebook_has_no_file_or_network_io(self):
        notebook = json.loads((ROOT / "notebooks" / "first_l_qgt_probe.ipynb").read_text())
        code = "\n".join(
            cell["source"] if isinstance(cell["source"], str) else "".join(cell["source"])
            for cell in notebook["cells"]
            if cell["cell_type"] == "code"
        )
        forbidden = ["open(", "read_csv", "read_json", "Path(", "requests", "urllib", "socket"]
        for token in forbidden:
            self.assertNotIn(token, code)

    def test_generated_summary_refuses_light_and_particle_labels(self):
        summary = json.loads((ROOT / "results" / "summary.json").read_text())
        not_established = summary["interpretation"]["not_established"]
        self.assertTrue(any("no output is declared to be light" in item for item in not_established))
        self.assertTrue(any("no particle identity" in item for item in not_established))
        self.assertTrue(summary["causal_index_is_not_physical_time"])


if __name__ == "__main__":
    unittest.main()
