# Branching route graph custody

CP19 generalizes CP18's ordered route into a bounded connected adjacency graph.

## Retained structure

- 3 to 5 stable graph nodes;
- 2 to 8 canonical undirected edges;
- one stable traveler identity;
- one active node containing the zone-local actor;
- independent resident or wordless-snapshot custody for every inactive node;
- one graph-scoped successful-handoff counter.

## Canonical edge admission

Each supplied pair `(a,b)` is normalized to `(min(a,b), max(a,b))`. The edge
set is sorted lexicographically, duplicates are rejected, connectivity from node
zero is verified, and stable edge keys are assigned in canonical order. The same
graph therefore has the same edge identities regardless of declaration order.

An edge is admitted only when it joins the current active node to the requested
destination. A missing edge rejects before either Phase/world participant is
staged.

## Pair-local publication

The source and destination cells each select their own primitive from their own
retained state. The graph layer never selects `B`, `Q`, or `L`. Source despawn,
destination spawn, both Phase/Orthad transitions, active-node replacement, and
the graph receipt publish together or not at all.

## Residency boundary

Eviction and restoration are memory-custody operations. They do not advance
Phase state, mutate world state, select a primitive, choose a branch, or increase
the graph commit ID.

## Mathematical boundary

CP19 continues to use the recovered local active-axis Orthad kernel. The full
lifted object, primary pairing, opposed-chart matrices, and directed-transfer
recurrences are now accepted current-canon results and are ready for exact
integration. CP19 remains a historical pre-integration checkpoint.
