#!/usr/bin/env python3
from __future__ import annotations

import csv
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def require(condition: bool, message: str) -> None:
    if not condition:
        raise SystemExit(f"FAIL: {message}")


subprocess.run([sys.executable, str(ROOT / "source" / "light_identification_exact.py")], check=True, stdout=subprocess.DEVNULL)
summary = json.loads((ROOT / "results" / "summary.json").read_text(encoding="utf-8"))
require(summary["all_gates_pass"], "summary gates")
cell = summary["first_light_cell"]
require(cell["c_exact"] == "55/144", "first cell c")
require(abs(cell["omega_cphi"] + 0.16612883781755583) < 1e-15, "first curvature")
require(cell["g_cphi"] == 0.0, "transverse cross metric")
require(abs(cell["plaquette_bargmann_phase"] - 0.06693751808656355) < 1e-15, "plaquette phase")
require(cell["gauge_rephase_max_phase_error"] < 1e-12, "gauge invariance")

with (ROOT / "results" / "interface_handoffs.csv").open(newline="", encoding="utf-8") as handle:
    handoffs = list(csv.DictReader(handle))
require([int(row["q_advances_in_completed_domain"]) for row in handoffs] == [5, 11, 23, 47, 95], "Q handoff cadence")
require(all(row["q_cadence_exact"] == "True" for row in handoffs), "exact cadence flags")
require([row["terminal_phase"] for row in handoffs] == ["+i", "-i", "-i", "-i", "-i"], "terminal handedness")

with (ROOT / "results" / "infrared_dispersion_fits.csv").open(newline="", encoding="utf-8") as handle:
    fits = list(csv.DictReader(handle))
last = fits[-1]
require(abs(float(last["mass_intercept_sq_fit"])) < 1e-9, "IR mass intercept")
require(abs(float(last["c_eff_fit"]) - 1.0 / 6.0) < 2e-4, "IR speed")

required_figures = {
    "01_native_massless_dispersion.svg",
    "02_speed_convergence.svg",
    "03_first_cell_curvature_by_domain.svg",
    "04_radiative_dilution.svg",
    "05_q_handoff_budget.svg",
}
require(required_figures == {path.name for path in (ROOT / "figures").glob("*.svg")}, "figure set")
print("Orthad light identification validation: PASS")
