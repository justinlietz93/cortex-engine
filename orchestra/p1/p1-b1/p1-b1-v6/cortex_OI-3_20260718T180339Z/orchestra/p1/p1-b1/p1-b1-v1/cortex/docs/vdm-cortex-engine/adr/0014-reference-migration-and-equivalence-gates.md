---
title: ADR 0014 Reference Migration And Equivalence Gates
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/vdm-rt-mapping.md
summary: Uses the Python runtime as a semantic reference while constructing the VDM Cortex engine in isolated gated slices.
---

# ADR 0014: Reference Migration And Equivalence Gates

## Status

Accepted as target migration strategy. Migration has not started.

## Context

The Python runtime contains important VDM behavior mixed with scan-heavy,
duplicated, transitional, and fail-soft machinery. A line-by-line port would
preserve accidental architecture. A clean rewrite without reference traces could
silently discard lawful dynamics.

## Decision

The VDM Cortex engine SHALL be built as a separate implementation against
explicit semantic traces from the current runtime and Phase/VDM native fixtures.

Migration slices SHALL be responsibility-scoped:

1. Entity identity and `NO_WORK` state stability.
2. One neuron, one edge, one walker retained custody fixture.
3. One admitted encounter and atomic three-entity transaction.
4. Sparse active-frontier expansion and topology staging.
5. Native Void dynamics and endogenous progression.
6. Causal residues of SIE, SIE v2, ADC, B1, maps, and memory.
7. Sensorimotor effect and reafference closure.
8. Persistence, replay, and existing-engram migration.
9. Dynamic entity population.

## Equivalence classes

Every migrated behavior must declare one of:

- bitwise equivalent;
- numerically equivalent under a stated tolerance and ordering contract;
- structurally equivalent with a named projection;
- deliberately revised with rationale and new evidence;
- intentionally retired as contamination.

## Invariants

- No migration gate uses wall time as a deterministic oracle.
- Optimization and numeric-law changes are not combined in one unexplained step.
- Tests compare authoritative state and effects, not only logs or launch success.
- The current runtime remains usable as a reference until its accepted
  responsibilities have target owners.
- Docs cannot mark a slice complete before executable evidence exists.

## Acceptance gate

Each slice ships its contract, fixture, negative controls, before/after evidence,
and first-divergence reporting before the next slice gains authority.

