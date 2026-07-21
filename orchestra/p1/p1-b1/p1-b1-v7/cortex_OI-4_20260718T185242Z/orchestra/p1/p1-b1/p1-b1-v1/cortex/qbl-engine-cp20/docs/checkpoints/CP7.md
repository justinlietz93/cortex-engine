# CP7: One-Zone World-Core Skeleton

## Status

Implementation complete. Native reference validation complete. Rust target validation pending on the Acer.

## Purpose

CP7 introduces the first authoritative world-data layer without granting it authority over primitive selection or inventing a world-level Xi/QBL cadence.

The world advances only from explicit admitted causes. If no cause is admitted, the host may continue polling or rendering but authoritative state does not advance.

## Implemented

- `world-core`, a `#![no_std]`, zero-dependency Rust crate;
- one fixed-capacity materialized zone;
- struct-of-arrays object storage;
- stable `ObjectKey` plus generational runtime handles;
- fixed 64-byte mutation intents;
- canonical cause and intent order;
- lifecycle, exclusive, and additive reducers;
- complete validation before commit;
- explicit request rejection for object-capacity exhaustion;
- no-work iterations that leave state and transition identity unchanged;
- inert world-level Xi admission port returning the legacy CP7 compatibility status `NotDerived`;
- independent C11 reference and native regression suite.

## Authoritative transition

```text
explicit admitted causes
+ bounded typed intents
    -> canonicalize
    -> validate identities, conflicts, capacities, and wide folds
    -> construct complete commit decision
    -> commit one world transition
```

No subsystem receives direct mutable access through this API.

## Scope

CP7 supports these v0 intents:

- `DespawnObject`;
- `SpawnObject` for Actor and Item;
- `ReplaceKinematics`;
- `ApplyHealthDelta`.

The remaining mutation-protocol kinds are intentionally not stubbed. They enter only with working storage and tests.

## Hard semantic boundary

The QBL/Orthad kernel exists and is executable, but the rule admitting a primitive transition as part of a world cause is not established by this checkpoint. The full lifted object and Orthad were completed later and are ready for integration; that current status does not retroactively add a world-admission contract to CP7.

Therefore CP7 does not:

- invoke the primitive kernel once per world transition;
- use a host frame or tick as QBL authority;
- use modulo-4, modulo-64, or any fixed cadence;
- infer world work from a primitive receipt;
- persist a primitive word in world state.

The `InertXiPort` reports the legacy `NotDerived` compatibility value and has no mutation method. That enum records CP7 implementation scope; it is not the current mathematical status of the lifted object or Orthad.

## Exit gate

CP7 closes when all of the following pass:

- no-work host iterations leave state unchanged;
- input permutations produce the same canonical committed state;
- stale handles fail after slot reuse;
- conflicting exclusive writers fault atomically;
- additive health contributions fold in a wide domain and saturate once;
- full-zone spawn is an explicit rejection and consumes no object key;
- intents without admitted causes fault without mutation;
- world-core has no imported QBL scheduler or word dependency;
- all CP0-CP6.1 tests remain green.
