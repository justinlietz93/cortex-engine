# Iterative executable roadmap

## Closed

### CP0: ABI proof
Rust/C/assembly-compatible layouts and direct assembly linkage.

### CP1: balanced refinement
Exact `B(u,v)=(v,u+v)` with checked fixed-width failure.

### CP2: primitive admission
Non-mutating `N(A)`, `j`, capacity, and unique `B > Q > L` inspection.

### CP3: atomic custody transition
Exactly one assembly-owned primitive mutation plus disposable receipt.

### CP4: packed trace oracle
Exact finite-prefix recording for differential verification only.

### CP5: transient primitive / retained local Orthad
The letter mutates the recovered active-axis state and is discarded.

### CP6: canonical retained-state persistence
Wordless snapshot, corruption rejection, atomic replacement, and continuation.

### CP6.1: semantic storage correction
Unused axis capacity is allocation slack, not authoritative Orthad state.

### CP7: admitted-cause one-zone world core
Fixed SoA storage, stable keys, typed intents, deterministic reducers, and
atomic commit.

### CP8: local-causal Phase/world transaction
One admitted local work boundary stages one autonomous QBL/Orthad mutation and
one local world transition. Both commit or neither commits.

### CP9: hierarchical causal pair coordination
Two cells participate in one version-guarded transaction while retaining local
QBL autonomy.

### CP10: bounded regional active frontier
A compile-time/fixed-capacity region atomically commits an admitted participant
subset, canonicalizes it by zone, and leaves inactive cells untouched.

### CP11: fixed-width exhaustion and wide retained storage
- multi-limb pair and product representation;
- deterministic caller provisioning;
- no assembly allocation;
- retry without duplicated Phase, world, or frontier mutation;
- retained-axis growth beyond the current u64 corridor;
- preserve CP8–CP10 atomicity across provisioning failure.

### CP12: combined local-cell persistence
- versioned snapshot containing wide Phase state and local world state;
- destroy/load/continue equivalence;
- independently streamable cells;
- no region or world-wide save barrier;
- no primitive word or global coordination state.

### CP13: version-tagged effect pipeline
- immutable render/audio/streaming effect records;
- source-region and source-cell versions;
- stale-result discard without presentation authority over simulation;
- no requirement that presentation systems become QBL kernels.

### CP14: deterministic impure-completion admission
- completion only for registered stream-request effects;
- stable content identity without machine-local addresses or timing;
- exact external arrival-order retention and replay;
- duplicate idempotence and atomic conflict rejection;
- stream-scoped admission IDs rather than a global tick.

### CP15: narrow playable streamed-world data slice
- one explicit bootstrap cause atomically spawns an actor and advances local Phase/Orthad state;
- one exact source-version stream request crosses the presentation boundary;
- shell completion admission remains observational;
- a separate explicit gameplay cause activates the zone only while the completion source is current;
- stale, duplicate, and world-fault paths preserve rollback and exactly-once behavior.

### CP16: streamed cross-zone handoff
Move one actor between independently retained source and destination cells only
after the destination stream request is satisfied. The handoff uses atomic pair
coordination, preserves both local QBL choices, and rolls back both cells on
stale completion, destination capacity failure, or participant fault.

### CP17: evictable origin and deterministic return journey
- snapshot and evict the empty origin after outbound traversal;
- keep the active zone locally advancing while the origin is nonresident;
- restore the exact wordless origin state;
- require a new explicit cause for atomic return;
- preserve traveler identity, rollback, retry, idempotence, and replay.

### CP18: retained multi-zone route custody
- bounded ordered routes of independently retained local cells;
- empty nonactive cells may be independently snapshotted and evicted;
- adjacent handoffs verify both local versions and publish both participants or neither;
- active work continues while other route members are nonresident;
- no global cadence, primitive dispatcher, or world-wide residency barrier.

### CP19: branching route graph custody
- bounded connected local adjacency graphs;
- canonical edge identity independent of declaration order;
- explicit branch admission with pair-local handoff atomicity;
- independent inactive-branch residency and snapshots;
- no graph-wide cadence or primitive dispatch.

### CP20: bounded multi-traveler graph occupancy
- up to four stable traveler identities in one retained graph;
- explicit node occupancy plus node and edge claim ownership;
- canonical same-edge conflict resolution by edge key, traveler key, and request key;
- deterministic overlapping-node exclusion;
- disjoint pair-local claims commute without graph-wide publication;
- no global scheduler, tick, or primitive dispatcher.

## Next

### Architectural review boundary
The current concrete executable roadmap is complete after CP20 target acceptance.
Review the full CP0–CP20 stack, ADR numbering, duplicated or missing decisions,
performance trends, abstraction boundaries, and the next evidence-backed roadmap
before adding another checkpoint.

### Next: integrate the completed dual-chart Orthad
The full lifted object and exact pairing, opposed-chart, and directed-transfer
recurrences are complete and **READY FOR INTEGRATION**. Carry them into an exact,
versioned post-CP20 revision while preserving CP0–CP20 as immutable provenance.
This integration track does not authorize an invented CP21 or a proxy recurrence.
