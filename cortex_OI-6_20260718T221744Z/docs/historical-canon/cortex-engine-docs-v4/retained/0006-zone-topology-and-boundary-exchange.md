# ADR 0006: Stable Zone Topology, Xi Lineage, and Boundary Exchange

## Status
Proposed

## Context

An open world cannot keep all detailed state active. The engine therefore needs streaming, but active memory location and loading order must not define world identity or simulation outcome.

The phrase "every cell knows its neighbors" is insufficient for boundaries, unloaded regions, topology edits, non-grid relationships, reconstructable base content, and phase-addressed inactive evolution.

## Decision

Partition the physical world into stable addressable zones. Each zone owns its interior state, generation lineage, persistent overlay, and causal local subsystem state. Neighboring zones exchange immutable boundary halos and staged next-tick messages.

Zone identity is derived from canonical world coordinates or a persisted ID, never from active-array position.

Zones use the canonical world Xi stream by default. Local expression is derived from the current or recorded Xi phase address plus stable zone identity. An independent zone Xi stream requires a separate accepted decision and persisted stream state.

## Invariants

- One authoritative owner exists for every physical site and entity at a tick boundary.
- Cross-zone writes are messages, not direct mutation.
- Boundary reads use a declared snapshot tick.
- Loading order does not alter canonical iteration, Xi routing, generation, or commit order.
- Unloaded-zone evolution follows an explicit policy: frozen, coarse-stepped, Xi-event-driven, analytically advanced, or bounded event-driven.
- A realized zone retains its generation receipt and is not silently regenerated under a later phase address.
- Zone migration preserves entity, generated object, topology, overlay, and phase-work identity.
- Unloading a zone does not mutate the canonical Xi stream.

## Detailed design

A zone record contains:

- `ZoneId` and coordinate extent;
- schema and generator versions;
- generation receipt or authored-base identity;
- packed local field buffers;
- entity membership;
- topology version;
- persistent mutation overlay;
- inbound and outbound boundary message buffers;
- local Xi-opened work cursors;
- optional coarse-state summary for inactive evolution.

At tick `t`, a zone evaluates against its own state at `t` plus neighbor halos labeled `t`. Outbound effects are committed into receiver inputs for tick `t+1`, unless a domain-specific substep contract states otherwise.

If an unloaded-zone policy reacts to Xi events, the event produces a bounded durable summary update or queued work record. The engine does not materialize the full zone merely because an Xi lane became active unless the route contract requires it.

## Consequences

### Benefits

- Streaming does not change identity.
- Zone-local work remains bounded.
- Xi lineage survives unload and regeneration.
- Parallel ownership is clear.
- Boundary behavior is replayable.
- Inactive zones can respond to selected Xi events without full-detail simulation.

### Costs and risks

- One-tick boundary latency must be accounted for in physical models.
- Large entities spanning zones require explicit ownership and overlap rules.
- Coarse inactive simulation can diverge from full-detail evolution unless transitions are carefully designed.
- Phase-event handling for unloaded zones requires strict budget and summary semantics.

## Alternatives considered

### Global flat active array with implicit neighbors

Rejected because activation order and compaction can change indices and identity.

### Direct pointers across zone boundaries

Rejected because unload, relocation, and parallel evaluation invalidate them.

### One independent Xi stream per zone by default

Rejected because persistence and phase transition cost scale with zone count without proving independent phase histories are needed.

### Simulate the entire world at full detail

Rejected under the target memory and CPU constraints.

## Verification gate

- Permuting active-zone storage order does not change Xi lane traces, generation hashes, or world hashes.
- Save, unload, reload, and continue matches uninterrupted execution.
- Boundary messages are canonical and capacity-bounded.
- Ownership transfer tests cover entities crossing zone boundaries.
- Realized zones retain the same generation receipt across unload and reload.
- Inactive Xi-event handling stays within its declared summary budget.

## Revisit triggers

- The world scale remains small enough that streaming complexity has no benefit.
- A non-spatial topology becomes dominant and requires a different partition key.
- A domain proves that independent zone phase custody is required.
