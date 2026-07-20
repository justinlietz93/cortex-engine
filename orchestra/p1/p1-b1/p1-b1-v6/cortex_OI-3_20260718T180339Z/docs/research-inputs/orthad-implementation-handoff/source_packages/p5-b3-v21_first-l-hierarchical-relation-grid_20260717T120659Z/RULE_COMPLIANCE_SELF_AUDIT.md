# Rule compliance self-audit

## Active authority

```text
ACTIVE RULE FILE: ORTHAD_RATIFIED_RULES_v1.2.md
ACTIVE RULE VERSION: v1.2
ACTIVE RULE SHA-256: b0a6a4a389c9a90f335c6da90e2b7314773c78b7d85c5f48e7a603d4255bf1d1
```

## ORTHAD-001

**Verdict:** PASS

**Evidence:** The package uses the active rule lock and the ratified v20 Auditor handoff as authority; all CF documents remain supporting sources.

## ORTHAD-002

**Verdict:** PASS

**Evidence:** `PrimitiveState.selected()` computes every `B`, `Q`, and `L` from the current custody predicates under strict priority.

## ORTHAD-003

**Verdict:** PASS

**Evidence:** No relation-grid, chart, transfer, or downstream source participates in primitive selection.

## ORTHAD-004

**Verdict:** PASS

**Evidence:** Each selected primitive updates the one common relation first and then induces both chart readings inside the same step.

## ORTHAD-005

**Verdict:** PASS

**Evidence:** The plus chart preserves each factor order and the minus chart reverses each retained factor; no primitive is split or inverted for one chart.

## ORTHAD-006

**Verdict:** PASS

**Evidence:** `RelationGrid` is the one primary four-component relation object. Both chart blocks and both transfers are induced from it.

## ORTHAD-007

**Verdict:** PASS

**Evidence:** Both typed transfers are recomputed from the updated chart maps before the next primitive selection; transfer-square and naturality residuals are zero.

## ORTHAD-008

**Verdict:** PASS

**Evidence:** No projector, terminal readout, source comparison, or downstream identification occurs inside `PrimitiveState`, `AxisRelation`, or `RelationGrid` recurrence code.

## ORTHAD-009

**Verdict:** PASS

**Evidence:** The exact word reaches `BQQBBBQBQBBQBBL`; `L` carries five prior quarter turns and adds none.

## ORTHAD-010A

**Verdict:** PASS

**Evidence:** The exact local laws `a -> a*u/(u+v)` and `a -> i*a` are extended to the actual retained relation without treating the scalar trace as the whole Orthad.

## ORTHAD-010B

**Verdict:** PASS

**Evidence:** The first `L` preserves the complete 55-edge old relation, old charts, and old transfers; opens one new axis; and extends all four relation components without projection.

## ORTHAD-011

**Verdict:** PASS

**Evidence:** The package supplies a complete first-`L` primary relation, both charts, both transfers, and the immediately following active `B/Q` recurrence. It states the second and later `L` scope separately.

## ORTHAD-012

**Verdict:** PASS

**Evidence:** CF03, CF14, CF15, CF18, CF19, and Branch 1 are used only after internal generation, and only as conditional projections, constraints, or historical provenance.

## ORTHAD-013

**Verdict:** PASS

**Evidence:** `ORTHAD_013_PROVENANCE.md` gives the exact chain from actual prior state plus selected primitive plus internal recurrence to every retained old/new relation, chart, and transfer component. Negative controls reject regeneration from metadata.

## New semantic assumptions

None.

## Rule-change proposals

None.

## Document conflicts

1. CF19 is historical pre-Orthad provenance and is not recurrence authority.
2. CF00 smooth descendants are downstream and do not generate the finite first-`L` object.
3. Mixed blocks are typed ordered placements, not scalar matrix entries.
4. The result is bounded to the first `L` and the immediately following `B/Q` updates.
