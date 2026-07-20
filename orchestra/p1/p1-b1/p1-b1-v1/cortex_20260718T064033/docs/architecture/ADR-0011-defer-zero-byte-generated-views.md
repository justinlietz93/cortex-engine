# ADR-0011: Defer zero-byte generated views

**Status:** Accepted, proposal deferred  
**Date:** 2026-07-18

## Context

Fable proposes storing zero bytes for `P`, both charts, and both transfers and
rebuilding them from custody and layer construction data. The handoff permits
lazy exact views but does not by itself prove that this storage plan retains all
required reconstruction inputs.

## Decision

No zero-byte claim is authorized for OI-1 or OI-2. The reference
implementation may materialize canonical structures. A later implementation
may remove stored view data only after a superseding ADR proves exact
observational equivalence and accounts for every retained reconstruction input.

## Required evidence

- Exact reconstruction of every point in old and active layers.
- All same-layer and cross-layer relation answers.
- Both chart images and both transfer images at all oracle checkpoints.
- Query and restore costs at realistic depths.

## Negative controls

- Remove or alter one layer boundary or anchor and require detection.
- Compare explicit and generated models after cache eviction and process
  restart.
- Reject cardinality-only, hash-only, and primitive-word-only substitutes.
- Inject wrong chart orientation and transfer direction; residuals must fail.
