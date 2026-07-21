# ADR-0042: bounded multi-traveler graph occupancy

## Status

Accepted for CP20, subject to target validation.

## Decision

One retained graph may hold up to four stable traveler identities. Each traveler
retains its current node, zone-local actor key, last consumed handoff cause, and at
most one pending claim. Nodes retain explicit traveler occupancy masks. Pending
handoffs retain explicit source-node, destination-node, and edge ownership.

A caller admits a bounded claim set. Admission is deterministic and independent of
request input order:

1. resolve each traveler's current source node and canonical edge key;
2. sort by edge key, stable traveler key, then request key;
3. verify both local versions before granting custody;
4. grant at most one owner per edge and per participating node;
5. mark later same-edge requests as conflict losers;
6. mark later overlapping-node requests as conflict losers.

Claim admission does not mutate Phase state or world state. Publishing one granted
claim stages only the claimed source and destination cells. Each cell autonomously
selects and applies one QBL primitive. Source despawn and destination spawn publish
together or neither publishes. Provisioning or participant failure leaves the claim
and both authoritative cells unchanged for exact retry.

Disjoint claims may be published in either order and must converge to the same
retained graph state.

## Rejected alternatives

- one universal traveler queue;
- graph-wide lockstep publication;
- selecting winners by input order or wall-clock arrival;
- selecting QBL primitives from traveler identity, edge direction, or conflict rank;
- allowing a claim to mutate simulation before pair-local publication;
- treating claim-set identity as a global tick.

## Consequences

The graph now supports bounded multi-actor occupancy and deterministic contention
without importing a scheduler. Claims are explicit retained custody, not time.
Work remains proportional to the admitted active frontier. Empty nodes remain
independently streamable through CP12 snapshots.
