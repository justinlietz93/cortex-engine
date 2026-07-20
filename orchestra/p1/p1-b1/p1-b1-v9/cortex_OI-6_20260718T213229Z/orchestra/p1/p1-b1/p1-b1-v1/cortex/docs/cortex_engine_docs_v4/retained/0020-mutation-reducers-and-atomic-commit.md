# ADR 0020: Mutation Reducers and Atomic Commit Algebra

## Status

Accepted for v0

## Context

A deterministic sort alone does not define correct conflict behavior. The engine needs a field-level algebra that explains whether multiple proposals conflict, combine, or form a queue. Silent priority rules would hide architecture errors and make subsystem ownership ambiguous.

## Decision

Use the exact Mutation Protocol v0:

- fixed 64-byte intents;
- canonical lane/subsystem/source order;
- reducer classes `Lifecycle`, `Exclusive`, `Additive`, `Min`, `Max`, `SetMembership`, and `QueueAppend`;
- wide additive fold followed by one rounding and saturation step;
- tick fault on multiple exclusive writers;
- complete capacity validation before mutation;
- atomic commit of Xi, world, counters, queues, subsystem next state, hashes, and journal reservation.

## Rationale

The correct behavior depends on the target field, not on a universal winner policy. Addition should be order-independent over a wide exact domain. Exclusive ownership should fail visibly if violated. Queue order should be explicit. Lifecycle must preserve identity across transfer.

## Invariants

- No evaluator observes partially committed state.
- No reducer narrows before its full fold is complete.
- Failed validation leaves Xi and every authoritative store unchanged.
- Expected request rejection is journaled and distinct from a tick fault.
- No authoritative queue silently drops records.

## Alternatives considered

### Last-writer-wins

Rejected because it converts producer order into hidden authority.

### Per-intent saturating arithmetic

Rejected because the result can change when intent order changes.

### Direct mutation under locks

Rejected because visibility and thread schedule would become semantic.

### Partial commit of valid intents

Rejected for v0 because Xi and causal subsystem state could advance without the complete intended world transition.

## Verification gate

- golden intent-order fixtures;
- conflicting exclusive-writer negative control;
- permutation-invariant additive-fold tests;
- negative control proving per-step saturation is order-dependent;
- commit-failure snapshot equality;
- atomic cross-zone transfer fixture.
