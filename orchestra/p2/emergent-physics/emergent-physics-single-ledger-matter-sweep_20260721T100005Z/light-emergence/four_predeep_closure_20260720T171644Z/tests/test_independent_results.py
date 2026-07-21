#!/usr/bin/env python3
from __future__ import annotations

import csv
import json
import math
import unittest
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"


def rows(name: str) -> list[dict[str, str]]:
    with (RESULTS / name).open(newline="", encoding="utf-8") as handle:
        return list(csv.DictReader(handle))


class IndependentResultAudit(unittest.TestCase):
    def test_symbolic_maxwell_identities_are_exact(self):
        data = json.loads((RESULTS / "maxwell_symbolic.json").read_text(encoding="utf-8"))
        self.assertEqual(data["dE_dtheta_plus_B"], "0")
        self.assertEqual(data["dB_dtheta_minus_E"], "0")
        self.assertEqual(data["energy_residual"], "0")

    def test_every_L_handoff_is_exact(self):
        handoffs = rows("L_handoff_energy.csv")
        self.assertEqual([int(row["l_causal_index"]) for row in handoffs], [45, 103, 220])
        for row in handoffs:
            self.assertEqual(row["relations_byte_exact_after_L"], "True")
            self.assertEqual(Fraction(row["relation_energy_before_exact"]), Fraction(row["relation_energy_after_exact"]))
            self.assertEqual(Fraction(row["interface_packet_energy_before_exact"]), Fraction(row["retained_packet_energy_after_exact"]))
            self.assertGreater(float(row["outward_poynting_like_flux"]), 0.0)

    def test_charge_and_static_field(self):
        row = rows("wall_charge_and_coupling.csv")[0]
        self.assertAlmostEqual(float(row["measured_Qem_charge"]), -1.0, places=12)
        self.assertLess(float(row["charge_variance"]), 1e-12)
        self.assertLess(float(row["gauge_covariance_residual"]), 1e-12)
        self.assertLess(float(row["gauge_action_residual"]), 1e-12)
        self.assertLess(float(row["poisson_residual"]), 1e-12)
        self.assertGreater(float(row["coulomb_R2"]), 0.995)
        self.assertLess(float(row["yukawa_fitted_mass"]), 1e-5)

    def test_two_mode_host_closes(self):
        doublets = rows("doublet_degeneracy.csv")
        self.assertEqual(doublets[0]["endpoint_phase_left"], "-1i")
        self.assertEqual(doublets[0]["endpoint_phase_right"], "-1i")
        self.assertLess(float(doublets[0]["normalized_overlap_abs"]), 1e-6)
        self.assertLess(float(doublets[1]["normalized_overlap_abs"]), 1e-12)
        self.assertLess(float(doublets[1]["relative_norm_splitting"]), 1e-12)

    def test_CF16_charge_and_mass_rows(self):
        spectra = {row["state"]: row for row in rows("CF16_charge_mass_spectrum.csv")}
        self.assertEqual(float(spectra["nu_L"]["Qem"]), 0.0)
        self.assertEqual(float(spectra["nu_L"]["normal_mass_abs"]), 0.0)
        self.assertEqual(float(spectra["e_L"]["Qem"]), -1.0)
        self.assertEqual(float(spectra["e_R"]["Qem"]), -1.0)
        self.assertEqual(float(spectra["e_L"]["normal_mass_abs"]), 1.0)
        self.assertEqual(float(spectra["e_R"]["normal_mass_abs"]), 1.0)

    def test_fermion_exchange_and_Pauli(self):
        row = rows("fermion_exchange.csv")[0]
        self.assertAlmostEqual(float(row["antisymmetric_swap_expectation_real"]), -1.0, places=12)
        self.assertAlmostEqual(float(row["antisymmetric_swap_expectation_imag"]), 0.0, places=12)
        self.assertAlmostEqual(float(row["symmetric_control_swap_expectation"]), 1.0, places=12)
        self.assertEqual(float(row["same_mode_wedge_norm"]), 0.0)

    def test_photon_channel_exists_and_approaches_resonance(self):
        events = rows("photon_absorption_emission.csv")
        self.assertEqual([int(row["domain"]) for row in events], [1, 2, 3, 4])
        self.assertGreater(float(events[0]["max_absorption_probability"]), 0.1)
        best = max(events, key=lambda row: float(row["max_absorption_probability"]))
        self.assertEqual(int(best["domain"]), 4)
        self.assertEqual(int(best["harmonic"]), 15)
        self.assertLess(abs(float(best["detuning"])), 0.01)
        self.assertGreater(float(best["max_absorption_probability"]), 0.4)
        self.assertTrue(math.isclose(float(best["max_absorption_probability"]), float(best["max_emission_probability"]), rel_tol=0.0, abs_tol=1e-15))


if __name__ == "__main__":
    unittest.main()
