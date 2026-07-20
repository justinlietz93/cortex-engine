# ADR-0040: retained multi-zone route custody

## Status

Accepted for CP18.

## Decision

A route is a bounded ordered set of independently retained local Phase/world
cells. Exactly one route member owns the traveler at a time. Empty nonactive
members may be represented either by a resident cell or by the exact CP12
wordless cell snapshot.

An adjacent handoff is one staged pair transaction:

1. verify route identity, adjacency, residency, traveler ownership, and both
   expected local commit IDs;
2. stage the complete route;
3. let the source cell autonomously select and apply one QBL primitive, then
   despawn its zone-local actor;
4. let the destination cell autonomously select and apply one QBL primitive,
   then spawn the same stable traveler identity as a new zone-local object key;
5. publish the staged route only after both participants succeed.

Residency changes do not advance Phase state, mutate world state, select a
primitive, or increment the route handoff receipt.

## Rejected alternatives

- a global route tick;
- keeping every route member resident;
- mapping route direction to B, Q, or L;
- allowing a snapshot restore to trigger gameplay;
- publishing source despawn before destination spawn succeeds;
- using one universal world commit counter.

## Consequences

The retained route is globally coherent but locally advanced. Memory use scales
with the resident frontier plus exact snapshots, not with every zone in the
route. The route commit ID is scoped evidence for successful handoffs only.
