from __future__ import annotations

import importlib.util
import json
import sys
from pathlib import Path

EXPECTED_CLASSES = {
    **{f"V21L{i:03d}": "CURRENT-CANON RESULT" for i in list(range(1,14)) + [15,17]},
    "V21L014": "CONDITIONAL DOWNSTREAM",
    "V21L016": "CONDITIONAL DOWNSTREAM",
    "V21L018": "CONDITIONAL DOWNSTREAM",
    "V21L019": "CONDITIONAL DOWNSTREAM",
    "V21L020": "RECOVERED",
    "V21L021": "RULE",
    "V21L022": "RULE",
    "V21L023": "RULE",
}


def main() -> None:
    root = Path(sys.argv[1]).resolve()
    errors: list[str] = []

    claims = json.loads((root / "outputs/CLAIM_REGISTER.json").read_text(encoding="utf-8"))
    mapping = {row["claim_id"]: row["active_class"] for row in claims}
    if mapping != EXPECTED_CLASSES:
        errors.append("claim classes differ from exact expected assignments")

    spec = importlib.util.spec_from_file_location(
        "v21_verify_model", root / "src/first_l_hierarchical_relation_grid.py"
    )
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    assert spec.loader is not None
    spec.loader.exec_module(module)
    result = module.calculate()
    if result["computed_verdict"] != "PASS":
        errors.append("exact calculation failed")
    if result["passed_checks"] != result["total_checks"]:
        errors.append("not all exact model checks passed")
    if result["scope"]["all_depth_L_recurrence"] != "OPEN":
        errors.append("all-depth scope was overclaimed")
    if result["first_L_grid"]["block_counts"] != {
        "old_old": 55, "old_new": 22, "new_old": 22, "new_new": 1
    }:
        errors.append("first-L block counts differ")
    if result["conservation_difference"] != 0:
        errors.append("old-layer conservation failed")

    report = (root / "FIRST_L_HIERARCHICAL_RELATION_GRID_DERIVATION.md").read_text(encoding="utf-8")
    required = [
        "typed ordered placements",
        "No scalar coefficient",
        "This is not the rejected whole-object rotation",
        "A second or later `L`",
        "Rec}_{\\mathrm o}\\circ E_Q",
    ]
    for phrase in required:
        if phrase not in report:
            errors.append(f"required phrase absent: {phrase}")

    forbidden = [
        "all-depth L recurrence is proved",
        "CF19 supplies the first-L",
        "mixed blocks are zero",
        "projector generates the relation grid",
        "rotate the complete old and new object by Q",
    ]
    lower = report.lower()
    for phrase in forbidden:
        if phrase.lower() in lower:
            errors.append(f"forbidden claim present: {phrase}")

    notebook_quality = json.loads((root / "outputs/NOTEBOOK_QUALITY.json").read_text(encoding="utf-8"))
    if notebook_quality["computed_verdict"] != "PASS":
        errors.append("notebook quality failed")
    if notebook_quality["claim_cells"] != 20:
        errors.append("notebook does not have 20 claim cells")
    if len(list((root / "figures").glob("*.png"))) != 20:
        errors.append("figures folder does not contain 20 PNG files")

    controls = result["controls"]
    if not all(value > 0 for value in controls.values()):
        errors.append("one or more negative controls did not discriminate")

    output = {
        "registered_claims": len(mapping),
        "model_checks": f"{result['passed_checks']}/{result['total_checks']}",
        "notebook_claim_cells": notebook_quality["claim_cells"],
        "figure_files": len(list((root / "figures").glob("*.png"))),
        "errors": errors,
        "computed_verdict": "PASS" if not errors else "FAIL",
    }
    print(json.dumps(output, indent=2, sort_keys=True))
    if errors:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
