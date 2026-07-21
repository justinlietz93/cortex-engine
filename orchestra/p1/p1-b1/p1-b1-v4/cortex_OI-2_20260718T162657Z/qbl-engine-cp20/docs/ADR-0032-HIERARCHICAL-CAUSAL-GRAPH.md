# ADR-0032: Hierarchical causal graph instead of a global QBL dispatcher

## Status

Accepted for CP9.

## Context

A proposed fractal architecture correctly identified that deterministic,
versioned causal transactions can compose across engine subsystems. The proposal
also introduced a global causal tick and an orchestrator-owned primitive queue.
Those mechanisms would conflict with local-causal progression and autonomous
QBL custody.

## Decision

Use hierarchical coordinators that operate only on dependency sets crossing
local ownership boundaries.

Coordinators:

- admit cross-cell work;
- verify participant versions;
- stage participant-local transactions;
- publish all participants or none;
- emit scoped causal receipts.

Coordinators do not:

- advance inactive cells;
- own a global simulation tick;
- select or queue `B`, `Q`, or `L`;
- turn rendering, audio, or streaming into Orthad-bearing kernels;
- define gameplay meaning from primitive identity.

## Consequences

Positive:

- unrelated regions continue independently;
- cross-region interactions remain deterministic;
- stale work is rejected before mutation;
- transaction rollback composes across cells;
- causal history can be represented as a partial order;
- future parallel execution can use immutable versions and canonical conflict
  rules.

Costs:

- participant state is copied in CP9 v0;
- multi-cell coordination is slower than one local commit;
- persistent causal-edge storage is not yet present;
- memory-safe parallel publication remains future work.

## Rejected alternative

A universal dispatcher with a global tick and pending primitive queues was
rejected because it would make local advancement depend on centralized cadence
and would transfer QBL selection authority out of `X_t`.
