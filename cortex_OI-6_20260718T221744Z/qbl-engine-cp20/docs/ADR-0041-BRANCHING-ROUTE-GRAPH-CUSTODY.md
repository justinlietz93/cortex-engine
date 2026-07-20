# ADR-0041: branching route graph custody

## Status

Accepted for CP19.

## Decision

A traversable world corridor may be represented as a bounded connected
undirected adjacency graph of independently retained local Phase/world cells.
Node identity is stable. Residency is independent. Edge input order is not
semantic: every edge is normalized, sorted by canonical endpoint order, and
assigned one graph-scoped edge key.

One admitted edge handoff performs exactly one pair-local transaction:

1. verify graph identity, destination range, canonical edge membership,
   residency, traveler ownership, and both expected local commit IDs;
2. stage the complete graph custody object;
3. let the source cell autonomously select and apply one QBL primitive, then
   despawn its zone-local actor;
4. let the destination cell autonomously select and apply one QBL primitive,
   then spawn the same stable traveler identity under a new zone-local key;
5. publish the staged graph only after both participants succeed.

Nodes outside the admitted edge are not transaction participants. Empty
inactive nodes may remain resident or may be represented by exact CP12 wordless
snapshots.

## Rejected alternatives

- graph-wide stepping or a universal graph tick;
- selecting a QBL primitive from edge direction or edge identity;
- treating edge declaration order as semantic;
- publishing one endpoint before the other succeeds;
- forcing inactive branches to remain resident;
- allowing snapshot restoration to trigger traversal.

## Consequences

Branch selection remains an explicit admitted gameplay cause. The graph does
not choose the branch and does not dispatch primitives. Work remains confined
to the admitted edge and active local frontier. The graph commit ID is scoped
evidence for successful handoffs, not a global clock.
