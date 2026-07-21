#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import pandas as pd

ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"
raw_path = RESULTS / "prediction_evaluation_raw.json"
if not raw_path.exists():
    generated = RESULTS / "prediction_evaluation.json"
    generated.rename(raw_path)
raw = json.loads(raw_path.read_text())
plaquettes = pd.read_csv(RESULTS / "burden_plaquette_census.csv")
pairs = pd.read_csv(RESULTS / "disjoint_triplet_pair_census.csv")
triplets = pd.read_csv(RESULTS / "triplet_cluster_census.csv")

final = {}
for key in [f"P{index}" for index in range(1, 11)]:
    final[key] = {
        "status": "PASS" if bool(raw[key]["pass"]) else "FAIL",
        "raw_metrics": raw[key],
    }

final["P7"]["status"] = "PARTIAL"
final["P7"]["assessment"] = (
    "All 6118 generated burden plaquettes are exact-nonunit and affine controls vanish exactly. "
    "The defect is pervasive rather than localized specifically to cadence changes."
)

separated = pairs[pairs["hierarchy_gap"] > 0]
separated_below = int((separated["cross_minus_internal"] < 0).sum())
final["P9"]["status"] = "PARTIAL"
final["P9"]["assessment"] = (
    f"{int(triplets['contiguous'].sum())} contiguous triplet clusters occur, but among "
    f"{len(separated)} separated triplet pairs, {separated_below} fall below the internal-density baseline."
)

final["P10"]["status"] = "FAIL"
final["P10"]["assessment"] = (
    "The endpoint bundle has one +i singleton and ten -i lines, so this channel does not generate two independent neutral centers."
)

counts = {
    status: sum(1 for value in final.values() if value["status"] == status)
    for status in ["PASS", "PARTIAL", "FAIL"]
}
(RESULTS / "prediction_evaluation.json").write_text(
    json.dumps({"counts": counts, "predictions": final}, indent=2, default=str) + "\n",
    encoding="utf-8",
)

summary = json.loads((RESULTS / "summary.json").read_text())
summary["prediction_status_counts"] = counts
summary["prediction_pass_count"] = counts["PASS"]
summary["prediction_partial_count"] = counts["PARTIAL"]
summary["prediction_fail_count"] = counts["FAIL"]
summary["prediction_total"] = 10
summary["prediction_results_final"] = final
summary["strict_closures"]["multi_baryon_candidate_only"] = True
summary["strict_closures"]["separated_multi_baryon_binding"] = False
summary["strict_closures"]["repeated_neutral_atomic_centers"] = False
summary["gravity_scope"] = (
    "Exact 2D CF12 burden-carrier plaquette over generated domain/local-Q coordinates; "
    "full P/Omega/T relational transport plaquette remains a separate extraction."
)
(RESULTS / "summary.json").write_text(
    json.dumps(summary, indent=2, default=str) + "\n", encoding="utf-8"
)
print(json.dumps(counts, indent=2))
