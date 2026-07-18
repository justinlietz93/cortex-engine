# Corrected Implementation Plan

## Phase 0: World-core contracts

- implement IDs, coordinates, fixed-point types, capacities, and error enums;
- implement fixed-capacity struct-of-arrays zone and object stores;
- implement typed intents, validation, atomic commit, and state hashing;
- retain the v4 `XiPort` with its legacy `NotDerived` compatibility result until the versioned Orthad integration revision lands;
- prevent the legacy RST harness from linking into world mutation APIs.

**Exit gate:** deterministic one-zone transitions and replay with Xi disabled.

## Phase 1: Domain-admitted execution

- ordered external input admission;
- explicit local physics integration cause;
- boundary message admission;
- retained cursors for unfinished bounded work;
- no-work host iterations that do not alter world state.

**Exit gate:** host service/render rates do not change authoritative hashes.

## Phase 2: Persistence and multi-zone transfer

- canonical checkpoint and journal;
- packed disposable zone cache;
- atomic carried-object transfer groups;
- overlay compaction and reload.

**Exit gate:** save/load and zone-order permutations reproduce hashes.

## Phase 3: Connectome reference and packed redesign

- bounded observation and influence frames;
- current reference integration without Xi scheduling;
- packed edges, reusable scratch, sparse worksets;
- benchmark numeric and adjacency candidates.

**Exit gate:** zero general allocations after warm-up and accepted equivalence contract.

## Phase 4: True Xi integration

**READY FOR INTEGRATION.** The full lifted object and complete Orthad recurrence are accepted current-canon results. `spec/XI_INTEGRATION_BLOCKER.md` now records the compatibility path and exact integration contract.

Integration work:

- implement the exact state and transition/admission law;
- add negative controls against the legacy RST scheduler;
- map lawful Xi outputs to typed world intents without importing time;
- version persistence and replay;
- carry the accepted Lean 4 and notebook companions;
- benchmark actual Xi contribution separately from world-core performance.
