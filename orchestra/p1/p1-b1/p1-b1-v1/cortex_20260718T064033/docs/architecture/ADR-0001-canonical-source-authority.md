# ADR-0001: Canonical source authority

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The repository contained two Cortex-shaped trees. The root carried the older
CP-era mathematical boundary, while the nested Orchestra snapshot carried the
closure update. Older Cortex v4, VDM, checkpoint, and retrospective documents
also used status language that was accurate before completion of the lifted
object.

## Decision

There is one active architecture tree: `docs/architecture/`.

Authority is resolved by scope in this order:

1. The copied Orthad v1.3 rule lock governs retained mathematical rules and
   their accepted status.
2. The copied `orthad-implementation-handoff` governs the concrete exact
   transition contract, derivations, reference implementation, scope, and
   validation oracles where compatible with item 1.
3. Active accepted ADRs govern Cortex implementation decisions without
   weakening items 1 or 2.
4. CP0 through CP20 code and tests govern compatibility behavior of the frozen
   executable baseline where they do not conflict with items 1 or 2.
5. Fable observations and engineering designs are proposal input only.
6. Historical canon and Orchestra snapshots provide provenance only.

An active ADR may choose an implementation representation, but it may not
weaken a rule-lock or handoff invariant. A conflict with an Orthad invariant
requires the user-ratified rule-change process, not an implementation
convenience ADR.

The nested `orchestra/p1/p1-b1/p1-b1-v1/cortex/` tree is an immutable workflow
snapshot. It is not a second project root.

## Consequences

- Old files remain readable and byte-preserved where practical.
- Historical status language is interpreted in its original time context.
- Copying a proposal into the repository does not ratify it.
- New decisions receive a single sequence in this directory.

## Verification

- Root and documentation indexes point to this architecture tree.
- Active documentation contains no claim that the completed relation, charts,
  transfers, or Orthad recurrence are missing.
- A repository audit reports every competing tree as historical, input, or
  provenance.

## Sources

- `docs/research-inputs/orthad-implementation-handoff/README_FIRST.md`
- `docs/research-inputs/orthad-implementation-handoff/IMPLEMENTATION_CONTRACT.md`
- `docs/research-inputs/orthad-implementation-handoff/SCOPE_BOUNDARY.md`
- `docs/research-inputs/orthad-rule-lock-v1.3/ORTHAD_RATIFIED_RULES_v1.3.md`
- `docs/research-inputs/orthad-rule-lock-v1.3/VALIDATION_REPORT.md`
