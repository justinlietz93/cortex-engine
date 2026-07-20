# Capacity and Budget v0

## Status

Normative for the `xi-world-v0` profile. Capacity values are profile-locked, not universal constants.

## 1. Capacities

| Resource | Default or hard capacity |
|---|---:|
| Default active zones | 9 |
| Hard active zones | 27 |
| Object slots per zone | 2,048 |
| Object-key lookup buckets per zone | 4,096 |
| Relation slots per zone | 8,192 |
| Overlay records before required compaction | 4,096 |
| Mutation intents per accepted tick | 65,536 |
| Cross-zone boundary messages per tick | 8,192 |
| Pending generation requests | 256 |
| Active phase-work records | 1,024 |
| Generation admissions per carry | 1 |
| Surface sites materialized per tick | 256 |
| In-memory journal ring | 8 MiB |
| Default checkpoint interval | 4,096 accepted ticks |

## 2. Memory targets

The authoritative world core excludes renderer resources and the optional connectome state.

```text
Default active profile target: <= 64 MiB
Hard active profile target:    <= 128 MiB
```

The implementation must report measured memory by store. A release build that exceeds the hard target on the target machine fails the v0 gate.

## 3. Why the object and lookup capacities are paired

The lookup table has exactly twice as many buckets as object slots. Linear probing remains at or below a 0.5 load factor even at full object capacity. This bounds probe growth without requiring a randomized hash table or tick-time resize.

## 4. Reservation before evaluation

Every subsystem declares:

- maximum work items consumed;
- maximum intents emitted;
- maximum queue records created;
- scratch bytes required.

The tick coordinator reserves these capacities before running the subsystem. A subsystem may emit fewer records. Emitting more is a tick fault.

## 5. Overflow policy

Only three authoritative outcomes exist.

### Hard fault

Used when an invariant or promised budget is broken. No tick commits.

Examples:

- mutation buffer overflow;
- boundary queue overflow;
- conflicting exclusive writes;
- invalid internal handle;
- journal reservation failure after claiming available capacity.

### Deterministic deferral

Used for already accepted Xi-opened work. The work record and cursor remain authoritative. The next accepted tick continues from the same cursor.

Examples:

- generation materialization budget exhausted;
- overlay compaction scheduled but not completed;
- bounded analysis queue not drained.

### Explicit request rejection

Used for world requests that cannot be admitted under current capacity.

Examples:

- spawn requested in a full zone;
- relation request in a full relation store;
- generation demand queue full before carry admission.

The rejection reason is journaled. Silent loss is forbidden.

## 6. Active-zone policy

The default streaming policy keeps up to nine zones materialized. Selection is deterministic:

1. zones containing persistent actors;
2. the player-owned zone;
3. zones with in-flight boundary messages or active phase work;
4. remaining demanded zones ordered by distance key then `ZoneKey`.

The hard limit of 27 may be used for vertical or dense boundary situations. If the hard limit would be exceeded, the request is deferred or rejected before commit. The engine does not evict a zone with uncommitted causal work.

## 7. Profile-change rule

Changing a capacity does not always change world semantics, but it can change admission, rejection, and work completion order. Therefore:

- object, relation, intent, boundary, pending-generation, and phase-work capacities require a phase-route or profile version update;
- changes must rerun all saturation, replay, and checkpoint-split fixtures;
- save files record the profile hash that produced them.
