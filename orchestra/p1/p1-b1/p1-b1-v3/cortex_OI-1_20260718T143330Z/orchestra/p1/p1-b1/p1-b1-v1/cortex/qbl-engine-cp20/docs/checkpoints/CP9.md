# CP9: Hierarchical causal pair coordination

## Objective

Prove that two independent Phase/world cells can participate in one atomic,
version-guarded cross-cell transaction without introducing a global tick or an
external QBL primitive dispatcher.

## Added implementation

- `phase-causal`, zero-dependency `#![no_std]` Rust crate;
- `phase-causal-cli` validation binary;
- `phase_causal_pair_v0` C11 reference;
- scoped regional coordination commit ID;
- expected-local-version guards;
- canonical zone ordering;
- two-cell staged all-or-none publication;
- CP9 native tests and benchmark;
- hierarchical-causality static audit.

## Acceptance gates

1. Pair no-work changes neither cell nor coordinator.
2. Two participants may autonomously select different primitives in one commit.
3. A fault in either participant publishes neither participant.
4. Stale participant versions fail before local mutation.
5. Caller participant order does not alter the result.
6. Unrelated cells remain unchanged.
7. Independent coordinators may use the same scoped commit ID.
8. Coordinator code contains no global tick, primitive queue, or direct QBL step.
9. CP0 through CP8 regressions remain green.

## Non-goals

- no N-way transaction graph;
- no cross-zone object identity migration;
- no persistent global event log;
- no render/audio/streaming pipeline;
- no new Orthad mathematics;
- no wide-pair arithmetic yet.
