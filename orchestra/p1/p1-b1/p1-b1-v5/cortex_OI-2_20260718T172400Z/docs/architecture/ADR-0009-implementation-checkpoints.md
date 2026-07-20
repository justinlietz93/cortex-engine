# ADR-0009: Implementation checkpoints

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The new implementation needs small, executable gates without extending the old
CP numbering or smuggling proposal details into the foundation.

## Decision

Use the Orthad Integration (`OI`) sequence:

| Checkpoint | Deliverable | Exit gate |
|---|---|---|
| OI-0 | Documentation authority migration | M0 |
| OI-1 | `orthad-core` aggregate, exact arithmetic and word, immutable pre-tick `B/Q/L` transition, canonical fingerprint, deterministic runner | M1 |
| OI-2 | Exact relation, point, chart, and transfer views | M2 |
| OI-3 | Versioned persistence and residency integration | M3 plus CP12/CP17 compatibility |
| OI-4 | Read-only Cortex port and retirement path for proxy surfaces | M4 plus M6 |
| OI-5 | First separately ratified world-admission policy, if a domain mapping is approved | M5 |
| OI-6 | Deep oracle, performance characterization, and release manifest | M7 plus all prior gates |

Each checkpoint is independently reviewable, has a deterministic manifest, and
keeps exact reference tests available. Performance budgets are measured and
ratified separately; they are not implicit acceptance criteria from Fable's
notes.

OI-5 may remain empty while OI-1 through OI-4 and OI-6 proceed. The absence of a
world mapping does not make the Orthad recurrence incomplete.

## Consequences

- Core mathematical implementation is separated from Cortex domain policy.
- Persistence and optimization proposals cannot enter OI-1 by assumption.
- Deep validation closes the implementation line without altering historical
  checkpoint meaning.

## Verification

- Every release identifies its OI checkpoint and satisfied migration gates.
- No checkpoint claims a later exact query or persistence property early.
- Proposed optimizations cite a superseding ADR before appearing in production.
- OI-1 cannot begin with an external operator parameter, fixed-width fallback,
  memory-layout fingerprint, or partially updated candidate state.
