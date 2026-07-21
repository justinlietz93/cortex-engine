from __future__ import annotations

import importlib.util
import json
import math
from pathlib import Path
import sys
import unittest

import numpy as np

PACKAGE = Path(__file__).resolve().parents[1]
SOURCE = PACKAGE / "source" / "native_baryon_transport_hydrogen.py"
spec = importlib.util.spec_from_file_location("native_stage", SOURCE)
module = importlib.util.module_from_spec(spec)
sys.modules["native_stage"] = module
assert spec.loader is not None
spec.loader.exec_module(module)


class NativeStageTests(unittest.TestCase):
    def test_recurrence_l_events(self) -> None:
        state = module.State.initial()
        events = []
        for tick in range(1, 3736):
            primitive, _ = state.tick()
            if primitive == "L":
                events.append(tick)
        self.assertEqual(events, [15, 45, 103, 220, 455, 923, 1860, 3735])

    def test_gamma_axes_anticommute(self) -> None:
        sx = np.array([[0.0, 1.0], [1.0, 0.0]])
        sz = np.array([[1.0, 0.0], [0.0, -1.0]])
        self.assertLess(np.linalg.norm(sx @ sz + sz @ sx), 1e-14)

    def test_mass_shell(self) -> None:
        mass = 0.9430935761049339
        momentum = 0.37
        sx = np.array([[0.0, 1.0], [1.0, 0.0]])
        sz = np.array([[1.0, 0.0], [0.0, -1.0]])
        values = np.linalg.eigvalsh(momentum * sz + mass * sx)
        self.assertAlmostEqual(values[-1] ** 2, mass**2 + momentum**2, places=13)

    def test_radial_attraction_binds(self) -> None:
        _, values, _ = module.radial_levels(0.2057221654321777, 0.07191120514956423, 0, 0.5, 1200.0, 1, -1.0)
        self.assertLess(values[0], 0.0)

    def test_repulsive_control_does_not_bind(self) -> None:
        _, values, _ = module.radial_levels(0.2057221654321777, 0.07191120514956423, 0, 0.5, 1200.0, 1, +1.0)
        self.assertGreater(values[0], 0.0)

    def test_exact_profile_probability(self) -> None:
        weights, _ = module.exact_profile(19, module.Fraction(196418, 514229))
        self.assertEqual(sum(weights), 1)
        self.assertEqual(weights[0], 0)
        self.assertEqual(weights[-1], 0)

    def test_expected_span_positive(self) -> None:
        summary = json.loads((PACKAGE / "results" / "summary.json").read_text())
        self.assertGreater(summary["baryon_expected_span"], 0.0)

    def test_hydrogen_level_ratio(self) -> None:
        spectrum = json.loads((PACKAGE / "results" / "native_hydrogen_spectrum.json").read_text())
        ratio = spectrum["s_levels"][1] / spectrum["s_levels"][0]
        self.assertAlmostEqual(ratio, 0.25, delta=2e-5)

    def test_transition_is_dipole_active(self) -> None:
        spectrum = json.loads((PACKAGE / "results" / "native_hydrogen_spectrum.json").read_text())
        self.assertGreater(abs(spectrum["one_s_to_two_p_z_dipole"]), 1.0)
        self.assertGreater(spectrum["one_s_to_two_p_gap"], 0.0)

    def test_packet_resonance(self) -> None:
        summary = json.loads((PACKAGE / "results" / "summary.json").read_text())
        resonance = summary["hydrogen"]["best_native_packet_resonance"]
        self.assertLess(abs(resonance["relative_detuning"]), 1e-6)
        self.assertEqual(resonance["q_budget"], 6 * 2 ** resonance["domain"] - 1)


if __name__ == "__main__":
    unittest.main()
