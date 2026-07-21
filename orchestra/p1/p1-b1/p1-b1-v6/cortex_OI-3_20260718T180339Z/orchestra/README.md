# Orchestra workflow provenance

This directory preserves agent workflow state, input archives, observations,
handoffs, and the corrected nested Cortex snapshot produced during the prior
migration step.

It is not an active project root. In particular,
`p1/p1-b1/p1-b1-v1/cortex/` is an immutable source snapshot, and
`p1/p1-b1/p1-b1-v1/orthad_implementation_handoff_20260717/` is the original
handoff placement. Current repository decisions live only at
`../docs/architecture/`.

Do not edit these workflow artifacts to change current architecture. Copy
accepted inputs into their classified top-level location and record decisions
through an active ADR.
