# Mutation Protocol v0

## Status

Normative for `mutation_protocol = 0`.

## 1. Principle

A mutation intent is not an instruction to write immediately. It is a typed proposal consumed by the authoritative validator and reducer. Xi state, world state, and accepted subsystem state advance only if the complete tick can commit.

## 2. Fixed record

The implementation stores each intent in one 64-byte record. Logical fields are:

```rust
pub struct MutationIntentV0 {
    pub lane_rank: u8,
    pub subsystem_rank: u8,
    pub kind: u16,
    pub flags: u32,
    pub source_zone: ZoneKey,
    pub source_object: ObjectKey, // zero for zone/global systems
    pub source_sequence: u32,
    pub target_field: u16,
    pub reducer: u8,
    pub reserved: u8,
    pub target: u64,
    pub aux: u64,
    pub value0: u64,
    pub value1: u64,
}
```

The physical representation must assert `size_of == 64` and use explicit endian encoding in persistence.

`source_sequence` starts at zero for each `(lane,subsystem,source_zone,source_object)` producer every tick and must be unique within that source.

## 3. Canonical order

Reference commit order is lexicographic:

```text
lane_rank
subsystem_rank
source_zone
source_object
source_sequence
kind
```

The optimized implementation may avoid sorting by writing into already partitioned lane/subsystem/zone buffers, but its emitted order must be identical to the reference order.

## 4. Reducer classes

Every target field declares exactly one reducer.

### 4.1 Lifecycle

Used for spawn, despawn, and zone transfer.

Rules:

- one object may have at most one lifecycle transition per tick;
- spawn allocates `ObjectKey` and slot only during commit;
- despawn detaches occupancy and relations before releasing the slot;
- transfer is atomic removal from source plus insertion into destination;
- a transfer group contains an actor, every item reachable through the v0 `Carries` relation, and those preserved relations; every member succeeds or none moves;
- destination slots for a group are allocated in ascending `ObjectKey`; carried items retain `surface_site = u16::MAX` and are not inserted into destination occupancy;
- a lifecycle transition conflicts with every exclusive write to the same object in the same tick unless that write is part of the same composite transition.

A duplicate lifecycle transition is a tick fault.

### 4.2 Exclusive replace

Used for fields that must have one owner per tick, including final kinematic state and topology replacement.

Rules:

- zero or one writer is valid;
- two or more writers to the same target and field are a tick fault;
- the engine never resolves this by priority or last-writer-wins.

### 4.3 Additive fold

Used for impulses, field flux, damage, and accumulated influence.

For a kappa-reduced field, the boundary tick is included without mid-tick visibility: validation folds `pending_at_tick_start + all current-tick flux intents`; if the KappaBoundary lane is active, commit applies the complete fold to the field and zeros pending, otherwise commit stores the complete fold back into pending.

Rules:

1. decode every contribution into the declared wide signed type;
2. fold in canonical intent order without narrowing;
3. apply one declared rounding operation;
4. saturate once to the target field range.

Saturating after each addition is forbidden because it is order-dependent.

### 4.4 Min or max fold

Used only where the domain declares a monotone bound. Inputs are reduced in any order because the operation is associative and commutative over the exact integer domain.

### 4.5 Set membership

Used for relation and flag membership.

For one `(target,member,kind)` tuple:

- duplicate adds collapse to one add;
- duplicate removes collapse to one remove;
- remove and add in the same tick are a conflict unless the intent kind explicitly declares replacement;
- relation multiplicity follows the relation-kind contract.

### 4.6 Queue append

Used for boundary messages and durable work records. Records append in canonical intent order. Queue capacity is validated before any append becomes visible.

## 5. v0 intent kinds

| Rank | Kind | Reducer | Purpose |
|---:|---|---|---|
| 0 | `DespawnObject` | Lifecycle | remove dynamic object |
| 1 | `TransferObject` | Lifecycle | preserve key while changing zone ownership |
| 2 | `SpawnObject` | Lifecycle | create actor or item |
| 3 | `ReplaceKinematics` | Exclusive | write final local position and velocity |
| 4 | `AddMoistureFlux` | Additive | accumulate surface moisture delta |
| 5 | `AddTemperatureFlux` | Additive | accumulate surface temperature delta |
| 6 | `ApplyHealthDelta` | Additive | integer actor health change |
| 7 | `AddRelation` | Set membership | insert local semantic edge |
| 8 | `RemoveRelation` | Set membership | remove local semantic edge |
| 9 | `SetSurfaceMaterial` | Exclusive | persistent local surface replacement |
| 10 | `AppendOverlay` | Queue append | record irreversible deviation |
| 11 | `OpenPhaseWork` | Queue append | create Xi-lineaged work record |
| 12 | `AdvancePhaseWork` | Exclusive | advance one work cursor |
| 13 | `SealPhaseWork` | Exclusive | mark Xi window closure |
| 14 | `AppendBoundaryMessage` | Queue append | stage next-tick cross-zone effect |
| 15 | `ApplyQuantizedInfluence` | Additive | world-facing connectome influence |

Adding an intent kind requires a mutation-protocol version increase unless it is explicitly reserved in the current version.

## 6. Validation sequence

Validation runs before mutation:

1. verify intent record encoding and lane ownership;
2. verify source sequence uniqueness;
3. resolve stable keys and generations;
4. verify target ownership and zone legality;
5. group by reducer target;
6. detect lifecycle and exclusive conflicts;
7. compute required object, relation, queue, and overlay capacity;
8. evaluate wide integer folds and range checks;
9. construct the complete commit plan;
10. compute journal record size and in-memory journal capacity.

If any hard condition fails, no Xi state, world state, counter, queue, or subsystem next state advances.

## 7. Commit sequence

The canonical commit plan applies:

1. removals and transfer-out detachments;
2. destination slot reservations and spawns in canonical request order;
3. occupancy and object-key index updates;
4. exclusive field replacements;
5. additive, min, and max folds;
6. relation removals then additions where no conflict exists;
7. overlay and phase-work records;
8. boundary queue appends;
9. Xi next state and subsystem next-state roots;
10. dirty-page hashes and journal record.

The visible result is one atomic accepted tick.

## 8. Fault and rejection distinction

### Tick fault

A tick fault indicates violated engine assumptions. Examples:

- conflicting exclusive writers;
- stale internal handle;
- output buffer overflow after a producer claimed to respect its budget;
- boundary queue overflow;
- invalid fixed-point encoding.

The tick does not commit.

### Request rejection

A request rejection is expected world behavior. Examples:

- no free object slot for a player-requested spawn;
- relation capacity reached;
- destination zone unavailable under the current active-zone policy.

The rejected request is represented in the accepted decision journal. Other valid intents may commit if the rejection policy was known before final plan construction.

## 9. Forbidden policies

The authoritative engine does not use:

- last-writer-wins;
- hash iteration order;
- silent drop-oldest or drop-newest;
- per-operation saturating addition;
- implicit heap growth;
- direct foreign-zone writes;
- partial Xi advancement after commit failure.
