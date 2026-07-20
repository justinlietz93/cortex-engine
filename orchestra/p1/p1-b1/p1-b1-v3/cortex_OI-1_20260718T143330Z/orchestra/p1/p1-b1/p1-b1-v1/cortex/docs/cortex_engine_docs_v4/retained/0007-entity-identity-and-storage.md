# ADR 0007: Generational Runtime Identity and Stable Generated Identity

## Status
Proposed

## Context

Entities are created, destroyed, unloaded, reloaded, and moved between zones. Reusing a numeric slot without a generation allows stale references to silently mutate a different entity.

A regenerable Xi-lineaged base world introduces a second identity requirement. Generated objects must have stable semantic identities so overlays can remove or modify them after unload and regeneration. Runtime slot identity alone is insufficient because packed arrays may be reordered or rebuilt.

A universal object model would add pointer chasing and per-object overhead. A universal ECS may add machinery that is not yet justified by the target workloads.

## Decision

Use two related identity layers:

1. **Runtime entity handle**: generational slot identity for fast active-state access;
2. **Stable semantic identity**: persisted identity for generated base objects, authored content, and long-lived references across reconstruction.

Use domain-specific struct-of-arrays storage for active state. Maintain explicit mappings only where a stable semantic identity must resolve to a current runtime handle.

## Invariants

- Reused runtime slots receive a new generation.
- Every runtime access validates generation in safe APIs.
- Persistent references serialize semantic IDs or complete runtime identity records, never raw pointers.
- Generated semantic IDs are deterministic functions of the accepted generation key and object channel/index.
- Entity iteration order is canonical when it affects authoritative results.
- Cross-zone transfer is a staged ownership transaction.
- Capacity behavior is deterministic.
- Regenerating a base zone reproduces the same generated semantic IDs.
- A tombstone targets semantic identity, not a transient slot.

## Detailed design

The initial runtime ID may be 64 bits:

```text
bits  0..31  slot
bits 32..55  generation
bits 56..63  namespace or kind
```

This exact split remains provisional until capacity analysis is complete. The durable format may store fields separately to permit future expansion.

A generated semantic ID is derived from:

```text
world root
+ generator version
+ Xi phase address
+ zone ID
+ local site or coordinate
+ content channel
+ stable local ordinal
```

The exact integer mixing contract is governed by ADR 0004. Semantic IDs are not required in every hot record. A compact local generated-ID table or deterministic ordinal mapping may be used when it preserves exact reconstruction.

Dense hot arrays use slot indexing. Sparse optional domains use bitsets plus packed values or separate handles. Variable-size text, dialogue, or authored metadata is referenced by content IDs and kept outside the simulation hot path.

## Consequences

### Benefits

- Stale runtime references fail safely.
- Generated objects remain targetable after unload and regeneration.
- Hot loops remain contiguous.
- Storage can be specialized by domain.
- Durable state is decoupled from pointers and packed-array order.

### Costs and risks

- Generation wrap must be defined.
- Semantic-to-runtime mapping consumes memory where required.
- Joining data across domains requires explicit gather logic.
- Tools need schema metadata to inspect SoA stores and generation lineage.

## Alternatives considered

### Pointer identity

Rejected because relocation, serialization, and streaming invalidate it.

### Runtime slot identity as the only durable identity

Rejected because regenerated or compacted zones may assign different slots.

### UUID for every hot access

Rejected as the primary runtime index because it increases storage and lookup cost. Wide IDs may still exist at content and provenance boundaries.

### General-purpose ECS immediately

Deferred until workload evidence demonstrates that dynamic composition outweighs the cost and complexity.

## Verification gate

- Stale handles are rejected after destruction and slot reuse.
- Generation wrap policy is tested.
- Canonical entity iteration is independent of allocation history.
- Zone transfer preserves runtime and semantic identity.
- Base regeneration reproduces generated semantic IDs.
- Tombstones and modifications resolve to the same generated object after reload.

## Revisit triggers

- Entity composition changes frequently enough that explicit stores cause excessive migration or duplicated indexing.
- Required entity counts exceed the selected ID bit allocation.
- Generated content can be represented entirely as fields with no object-level persistent targeting requirement.
