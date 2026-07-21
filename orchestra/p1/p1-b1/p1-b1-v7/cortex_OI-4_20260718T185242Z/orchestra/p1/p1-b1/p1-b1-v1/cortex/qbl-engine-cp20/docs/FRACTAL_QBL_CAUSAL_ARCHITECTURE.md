# Fractal QBL causal architecture

## Decision

The engine adopts the useful part of the proposed fractal QBL pattern:

```text
local causal transaction
    -> versioned dependency
    -> staged evaluation
    -> atomic publication
    -> scoped causal receipt
```

This pattern may repeat at object, interaction, region, zone, and world scales.

The engine does **not** adopt a universal simulation tick or a central queue of
`B`, `Q`, and `L` letters.

## Why the pattern is useful

The same transaction law can coordinate progressively larger dependency sets
without forcing unrelated state to advance. A local cell handles local work. A
regional coordinator participates only when a transaction crosses cell
ownership. A world-spanning boundary participates only when the dependency is
actually world-spanning.

The resulting runtime is:

```text
globally retained
locally advanced
hierarchically coordinated
```

Computation scales with the active causal frontier rather than total world size.

## QBL authority remains local

A coordinator may admit work and require exact input versions. It may not
select, queue, assign, replace, or reorder the primitive chosen by a local QBL
custody state.

```text
coordinator admits participant work
    -> each X_t independently self-selects B > Q > L
    -> each local Orthad mutates
    -> all participant world mutations validate
    -> every participant commits or none commits
```

Different participants in one cross-cell transaction may lawfully select
different primitives because their retained states differ.

## No universal causal tick

CP9 introduces a `coordination_commit_id`, but it is scoped to one regional
coordinator. It is evidence that one cross-cell transaction committed. It is
not:

```text
a simulation clock
a frame number
a primitive selector
a global total order
a reason for inactive cells to advance
```

Two independent coordinators may both hold commit ID `1`. Global history is a
partial order formed from local versions and cross-cell receipts.

## Deterministic dependency handling

Every participant supplies an expected local commit ID. The coordinator rejects
stale work before any local QBL or world mutation is attempted.

Participant evaluation is staged against cloned retained state. Canonical zone
ordering determines validation and fault precedence. Publication occurs only
after all participants succeed.

This removes semantic races without claiming that native parallel code is
automatically free of memory races. Threading and memory publication remain
separate implementation obligations.

## Presentation and I/O boundary

Rendering, audio, asset streaming, networking, and UI may use the same versioned
causal pattern without becoming QBL kernels.

They should consume or produce records tagged by retained state versions. An
impure completion such as asset loading should re-enter as an admitted event
identified by stable content and request IDs, never by a retained raw pointer.

The authoritative guarantee is deterministic simulation and deterministic
effect-command generation from the same admitted event stream. Bit-identical
GPU or audio hardware output across arbitrary platforms is not assumed.

## Rollback boundary

Authoritative retained state receives all-or-none commit guarantees.
Speculative presentation usually uses cancellation or discard:

```text
stale staged world transaction -> rollback
stale render commands          -> discard
stale streaming suggestion     -> supersede
already presented frame        -> no physical rollback
```

## CP9 scope

CP9 proves the smallest hierarchical case: two Phase/world cells coordinated by
one scoped regional coordinator.

It does not yet implement:

```text
cross-zone object identity migration
N-participant transactions
parallel worker publication
persistent causal graphs
renderer/audio/streaming effect queues
network reconciliation
```

Those must build on the same local-version and atomic-publication rules.

## CP10 extension

CP10 generalizes the two-cell proof into one bounded regional active frontier.
The recursive unit remains the local causal transaction, not a global QBL
scheduler.

A regional commit names only participating cells, validates every local version,
canonicalizes by zone key, stages the complete bounded region, and publishes all
participants or none. Cells outside the frontier are not evaluated.

Disjoint frontiers are required to commute at retained-state level when their
participant and mutation dependencies do not overlap. This is the first
executable step toward a causal graph whose work scales with the active frontier
rather than total world size.
