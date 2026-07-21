# ADR 0002: Explicit Authoritative World Data Engine

## Status
Proposed

## Context

The engine needs to store entities, local environmental fields, topology, relationships, persistent consequences, Xi-opened work, and causal subsystem state under a small memory budget. The design must support local simulation without turning every game concept into one universal table or one generic component framework.

The supplied Xi and connectome sources are computational kernels, not a complete world data model. Xi supplies a fixed phase state. The native connectome supplies a dynamic floating-point graph. Neither should be mistaken for the full world store.

The performance target requires two distinct storage modes:

- packed active state optimized for bounded local access;
- durable state separated into regenerable base, persistent mutation overlay, and non-derivable causal state.

## Decision

Implement a dedicated authoritative world-state engine in Rust with these first-class stores:

- `ZoneStore`: stable zone identity, packed active blocks, topology, boundary metadata, and generation receipts;
- `CellStore` or site-field arrays: fixed-extent local spatial fields;
- `EntityStore`: generational runtime slots and domain-specific struct-of-arrays data;
- `RelationStore`: bounded local relations that are not owned by the connectome;
- `OverlayStore`: persistent additions, modifications, and tombstones over regenerable base content;
- `SubsystemState`: versioned Xi, connectome, queues, counters, and other causal subsystem state;
- `PhaseWorkStore`: bounded Xi-opened work records and completion cursors;
- `MutationBuffer`: typed proposals awaiting validation and commit.

Do not adopt a general-purpose ECS, relational database, graph database, or raw heap snapshot as the foundational model.

## Invariants

- Identity never depends on a pointer, vector address, or load order.
- Active storage is bounded by configured capacities.
- Hot fields are contiguous and domain-specific.
- Packed durable blocks contain no process pointers or allocator metadata.
- Variable-size or rare data is kept outside the hot record.
- All authoritative mutation and registered subsystem next state pass through atomic commit.
- Durable state uses explicit serialization, not raw Rust object memory.
- Locality is defined by owned zone and cell coordinates, not by accidental adjacency in a vector.
- Regenerable base content never substitutes for persistent consequences.
- Xi phase work queues are explicit state, not hidden scheduler state.

## Detailed design

A minimal entity handle is:

```rust
#[repr(C)]
pub struct EntityId {
    pub slot: u32,
    pub generation: u32,
}
```

A zone may own parallel arrays such as:

```text
alive[]
generation[]
position_x[]
position_y[]
position_z[]
velocity_x[]
velocity_y[]
velocity_z[]
cell_membership[]
flags[]
```

This is not a requirement that every entity have every field. Separate stores can serve actors, items, fluids, vegetation, or other domains when their update patterns differ.

A materialized zone consists of pointer-free blocks:

```text
ZoneHeader
CellFields
EntityIdentity
PositionAndMotion
Topology
LocalRelations
MutationOverlay
SubsystemState
PhaseWorkState
```

Capacity exhaustion is an explicit result, not an implicit heap growth event. The caller may reject, defer through a bounded queue, compact, unload a zone, or apply a domain-specific replacement rule.

## Consequences

### Benefits

- The hot layout can be tuned to actual update patterns.
- State ownership is explicit.
- Stale entity references are detectable.
- Compatible packed blocks can be loaded directly.
- Xi-opened work remains replayable and bounded.
- Persistence and replay do not depend on in-memory container representation.
- The design can remain smaller than a general engine framework.

### Costs and risks

- Domain-specific stores require deliberate schema design.
- Cross-domain queries need explicit indices or bounded gather steps.
- Capacity planning becomes a product decision.
- Base/overlay separation requires stable generated identity.
- The initial implementation provides fewer generic editor conveniences than an off-the-shelf ECS.

## Alternatives considered

### General-purpose archetype ECS

Deferred. It may be reconsidered if measured workloads show frequent heterogeneous component composition that the explicit stores handle poorly.

### Relational database as live world state

Rejected for the real-time tick. A database may support tools, content authoring, or external analytics, but not direct per-cell simulation mutation.

### Graph database as universal state

Rejected because physical locality, dense fields, entity lifecycles, Xi phase state, and dynamic semantic relationships have different access patterns.

### One fixed `WorldCell` struct containing everything

Rejected because it forces rare and variable data into every cell and couples unrelated subsystem growth.

### Hide Xi work in the runtime scheduler

Rejected because phase-opened work affects future evolution and must be bounded, persisted, and replayed as authoritative state.

The exact v0 stores, widths, capacities, and lookup rules are fixed by ADR 0019 and `spec/WORLD_SCHEMA_V0.md`. The exact mutation and failure behavior is fixed by ADRs 0020 and 0022.

## Verification gate

- One-zone implementation runs 10,000 deterministic ticks.
- Stale-generation access is rejected.
- Capacity exhaustion and phase-work deferral have tested deterministic behavior.
- Canonical serialization round-trips without depending on memory address.
- Compatible packed blocks load without pointer fix-up.
- Base plus overlay plus causal state reproduces the materialized zone hash.
- Per-store memory usage is reported from real fixtures.

## Revisit triggers

- Profiling shows dominant cross-store gather overhead.
- Content requirements demand unbounded dynamic composition.
- A mature ECS meets the same determinism, allocation, persistence, phase-work, and footprint contracts with lower total complexity.
