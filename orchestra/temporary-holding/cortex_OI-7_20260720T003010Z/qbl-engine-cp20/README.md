# QBL Engine CP0–CP20

> **Authority notice:** This package is the frozen, tested CP0 through CP20
> executable substrate. Its checkpoint documents retain development history;
> they are not the active source for completed Orthad mathematics or new Cortex
> decisions. The full lifted object is complete and ready for implementation.
> Current architecture lives in `../docs/architecture/`.

This repository contains the accepted CP0–CP19 stack and CP20 bounded
multi-traveler graph occupancy.

## Current architecture

```text
admitted local work
    -> local X_t autonomously selects B > Q > L
    -> exact wide Phase/Orthad mutation
    -> validate local or regional world transaction
    -> publish everything or nothing
    -> snapshot one committed local cell independently when required
    -> emit immutable render/audio/stream effects tagged by source versions
    -> admit stable shell completion events into a replayable scoped stream
    -> require an explicit gameplay cause before completion-backed world activation
    -> atomically hand a stable traveler identity between independently active zones
    -> snapshot and evict an empty origin while the active zone continues
    -> restore the exact origin and atomically return the traveler under a new cause
    -> retain a bounded ordered route whose empty nonactive cells may be independently evicted
    -> atomically hand the traveler across adjacent resident route members
    -> canonicalize a bounded connected branch graph independent of edge declaration order
    -> atomically hand the traveler across one explicitly admitted graph edge
    -> retain multiple stable travelers with explicit node occupancy and node/edge claims
    -> deterministically resolve same-edge conflicts before pair-local publication
```

There is no global simulation tick, no external primitive dispatcher, no
assembly allocation, no permanent primitive-word dependency, and no world-wide
save barrier. Presentation and I/O boundaries have no direct simulation mutation
authority.


## CP20 result

CP20 completes the current concrete executable roadmap by admitting multiple stable
traveler identities into one retained graph:

1. up to four travelers retain independent stable identity, current node, actor key, and health;
2. node occupancy is explicit and multiple travelers may occupy one node;
3. handoff requests retain exact source and destination local versions;
4. bounded claim sets canonicalize by edge key, traveler key, then request key;
5. the canonical same-edge winner owns the edge and both participant nodes;
6. overlapping requests on different edges lose deterministically when a node is already owned;
7. claim admission does not mutate Phase or world state;
8. publishing one claim stages only the source and destination cells;
9. each participant autonomously selects its own QBL primitive;
10. provisioning failure preserves the exact claim and both cells for retry;
11. disjoint claims may publish in either order and converge to the same graph state;
12. empty nodes remain independently evictable through wordless CP12 snapshots.

The claim set is not a scheduler, global tick, pathfinder, or primitive dispatcher.
After CP20 target acceptance, the next step is the documented architectural review
boundary. No CP21 is currently specified.

## CP19 result

CP19 generalizes CP18's ordered path into a bounded connected adjacency graph:

1. three to five stable graph nodes retain independent local Phase/world cells;
2. undirected edge pairs normalize to canonical endpoint order;
3. canonical sorting assigns stable graph-scoped edge keys independent of input order;
4. disconnected and duplicate-edge graphs reject during construction;
5. a handoff requires an edge joining the active node to the explicit destination;
6. both local commit IDs are verified before either participant mutates;
7. source and destination autonomously select their own QBL primitives;
8. source despawn and destination spawn publish together or neither publishes;
9. inactive branches may be independently evicted and restored from exact wordless snapshots;
10. nonedge, stale, corruption, and provisioning failures preserve graph custody for retry;
11. duplicate handoffs are idempotent and replay reproduces the graph exactly.

The graph does not choose a route, advance a global tick, or dispatch `B`, `Q`,
or `L`. Branch choice remains an explicit admitted gameplay cause.

## CP18 result

CP18 extends the two-zone round trip into a bounded route of independently
retained local cells:

1. route slots retain stable zone identity while residency may change;
2. empty nonactive slots encode to exact CP12 wordless snapshots independently;
3. the active slot continues local admitted causes while other members are nonresident;
4. restore verifies checksum, zone, local version, Phase fingerprint, and world fingerprint;
5. adjacent handoff verifies both local commit IDs before staging any mutation;
6. source and destination autonomously select their own QBL primitives;
7. actor health and stable traveler identity survive zone-local key replacement;
8. source despawn and destination spawn publish together or neither publishes;
9. provisioning failure preserves the route and retries the same cause;
10. duplicate handoff is idempotent and replay reproduces the full retained route.

Route residency is memory custody, not simulation authority. The route commit ID
is scoped to successful handoffs and is not a global clock.

## CP17.1 correction

CP17.1 adds the missing test-only `phase-completions` path dependency required by
the `phase-return` crate test module. Runtime dependencies, native code, snapshot
formats, and CP17 semantics are unchanged.

## CP17 result

CP17 closes one streamed open-world round trip:

1. a completed CP16 handoff leaves the origin empty and the traveler active in the destination;
2. the origin is encoded with the exact CP12 wordless Phase/world snapshot;
3. resident origin memory is removed without advancing either simulation cell;
4. the active zone continues independent local causes while the origin is nonresident;
5. restoration verifies the exact zone key, local commit ID, Phase fingerprint, and world fingerprint;
6. corrupt or mismatched snapshots reject without publishing a partial origin;
7. a separate explicit return cause stages active-zone despawn and restored-origin spawn;
8. both cells autonomously select their own `B`, `Q`, or `L`;
9. provisioning failure rolls back both cells and permits retry of the same return cause;
10. duplicate return is idempotent and deterministic replay reproduces the journey.

Residency is not simulation authority. Snapshot availability does not advance QBL,
mutate world state, or trigger traversal.

## Build and test

```bash
make clean
make check
make sanitizer
make analyze
make benchmark
cargo test --workspace
cargo run -p phase-multigraph-cli -- demo
cargo run -p phase-multigraph-cli -- disjoint
cargo run -p phase-multigraph-cli -- provision
```

Or run the complete target script:

```bash
chmod +x scripts/validate_cp20_target.sh
./scripts/validate_cp20_target.sh
```

There are no crates.io dependencies.

## Mathematical boundary

The implemented Orthad component remains the recovered local active-axis
kernel. The full lifted object and complete Orthad recurrence are now accepted
current-canon results and are **READY FOR INTEGRATION** through an exact,
versioned post-CP20 revision. CP20 itself remains the validated pre-integration
baseline and does not map asset completion to QBL primitive selection. See
`docs/ORTHAD_INTEGRATION_STATUS.md`.
