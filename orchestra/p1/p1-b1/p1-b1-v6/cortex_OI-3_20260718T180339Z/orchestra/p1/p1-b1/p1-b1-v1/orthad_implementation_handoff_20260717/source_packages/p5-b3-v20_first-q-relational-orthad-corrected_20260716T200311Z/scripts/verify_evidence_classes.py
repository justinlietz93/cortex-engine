from __future__ import annotations

import json
import sys
from pathlib import Path


EXPECTED = {
    "V20Q001": "CURRENT-CANON RESULT",
    "V20Q002": "CURRENT-CANON RESULT",
    "V20Q003": "CURRENT-CANON RESULT",
    "V20Q004": "CURRENT-CANON RESULT",
    "V20Q005": "CURRENT-CANON RESULT",
    "V20Q006": "CURRENT-CANON RESULT",
    "V20Q007": "CURRENT-CANON RESULT",
    "V20Q008": "CURRENT-CANON RESULT",
    "V20Q009": "CURRENT-CANON RESULT",
    "V20Q010": "CURRENT-CANON RESULT",
    "V20Q011": "CURRENT-CANON RESULT",
    "V20Q012": "CURRENT-CANON RESULT",
    "V20Q013": "RULE",
    "V20Q014": "RULE",
}


def main() -> None:
    root = Path(sys.argv[1]).resolve()
    claims = json.loads((root / "outputs/CLAIM_REGISTER.json").read_text(encoding="utf-8"))
    mapping = {row["claim_id"]: row["active_class"] for row in claims}
    errors = []

    if mapping != EXPECTED:
        errors.append("claim classes differ from exact bounded assignments")

    report = (root / "FIRST_Q_RELATIONAL_ORTHAD_DERIVATION.md").read_text(encoding="utf-8")
    required = [
        "The accepted retained prefix is",
        "Its exact `L` count is zero.",
        "\\iota_{+,2}\\circ F_Q",
        "\\iota_{-,2}\\circ F_Q",
        "This package does **not** claim",
        "after one or more `L` steps",
    ]
    for phrase in required:
        if phrase not in report:
            errors.append(f"required bounded-scope phrase absent: {phrase}")

    forbidden = [
        "supplies the exact q component of the all-prefix",
        "for every previously generated finite relational orthad sector",
        "whole-retained-object formula is proved after l",
        "post-l q recurrence is closed",
    ]
    lower = report.lower()
    for phrase in forbidden:
        if phrase in lower:
            errors.append(f"forbidden overclaim present: {phrase}")

    result_json = json.loads((root / "outputs/FIRST_Q_RELATIONAL_RESULT.json").read_text(encoding="utf-8"))
    if result_json["scope"]["post_L_whole_object_Q_formula"] != "OPEN":
        errors.append("post-L scope is not OPEN")
    if result_json["scope"]["prior_L_count"] != 0:
        errors.append("prior L count is not zero")

    controls = {
        "rule_demotion_rejected": {**mapping, "V20Q013": "CURRENT-CANON RESULT"} != EXPECTED,
        "first_Q_demotion_rejected": {**mapping, "V20Q002": "PROVISIONAL"} != EXPECTED,
        "post_L_promotion_rejected": result_json["scope"]["post_L_whole_object_Q_formula"] == "OPEN",
    }
    if not all(controls.values()):
        errors.append("semantic negative control failed")

    output = {
        "registered_claims": len(mapping),
        "errors": errors,
        "negative_controls": controls,
        "computed_verdict": "PASS" if not errors else "FAIL",
    }
    print(json.dumps(output, indent=2, sort_keys=True))
    if errors:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
