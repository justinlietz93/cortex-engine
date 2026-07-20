# ADR 0003: System Boundaries and Atomic Mutation Authority

## Status
Proposed

## Context

The intended engine combines physical simulation, Xi phase state, a dynamic connectome, persistence, input handling, and rendering. Without a strict authority boundary, any subsystem can silently become a second world engine, making replay, testing, phase custody, and conflict resolution impossible.

Xi is especially sensitive because its next phase state may activate world work. The engine must not retain an Xi transition if the world consequences activated by that transition fail to commit. The connectome has the same transactional concern when its causal state advances and emits world influence.

## Decision

Create one authoritative atomic commit layer. Every subsystem is one or more of:

- a source of immutable observations;
- a producer of typed mutation intents;
- an owner of explicitly registered causal current and next state;
- an owner of non-causal scratch or cache state;
- or a read-only projection consumer.

During evaluation, a causal subsystem computes tick-local next state. The commit layer atomically accepts the next Xi state, accepted connectome state where causal, Xi-opened work queues, and shared world mutations for the tick.

A subsystem may freely mutate bounded scratch that does not influence future authoritative behavior. It may not replace its registered current causal state before commit.

## Invariants

- No subsystem stores raw mutable references into another subsystem across a phase boundary.
- Every causal state field has one owner and one commit point.
- Xi current state and world state cannot advance to different tick identities.
- Intent validation is deterministic and independent of thread schedule.
- Rejected intents and rejected subsystem transitions are observable and optionally journaled.
- Derived projections cannot feed back into authoritative state unless explicitly captured as an input.
- The same semantic event cannot be committed by two authorities.
- Failed or aborted ticks leave all registered causal current state unchanged.

## Detailed design

A registered subsystem transition contains:

- tick ID;
- subsystem ID and version;
- current-state version or hash;
- bounded next-state record or page set;
- emitted intents;
- capacity and validity status;
- optional semantic trace.

Each intent has:

- tick ID;
- Xi lane and phase address when applicable;
- source subsystem;
- stable source sequence number;
- target zone and target identity;
- operation kind;
- bounded payload;
- optional precondition version;
- conflict class.

Canonical order is defined over semantic fields, never pointer addresses. Producers should emit in lane and partition order. A stable sort remains the reference fallback.

Conflict rules are operation-specific. Examples:

- additive field deltas may be accumulated in canonical order;
- exclusive entity moves may accept the first valid intent by priority key;
- entity destruction invalidates later same-tick writes to that generation;
- topology edits may be deferred if both sides of a boundary are not active;
- a subsystem next state is rejected if its required world intents fail an atomic precondition.

## Consequences

### Benefits

- Replay records have a clear causal boundary.
- Xi phase custody cannot drift away from world consequences.
- Subsystems can evolve independently behind typed adapters.
- Conflicts become explicit policy rather than incidental call order.
- Rendering and tools remain non-causal by default.

### Costs and risks

- Tick-local next state may require additional buffers or sparse page staging.
- Intent construction and validation add code and memory traffic.
- Very fine-grained intents may be too expensive, requiring batched domain records.
- Poorly chosen atomic groups can reject too much useful work.

## Alternatives considered

### Let each subsystem commit its own causal state immediately

Rejected because tick failure can split Xi, connectome, and world history.

### Direct mutation through shared references

Rejected because it couples order, ownership, and replay to call structure.

### Event bus where every consumer may mutate state

Rejected because an event transport is not an authority model.

### Xi or connectome as universal decision-maker

Rejected because neither subsystem alone encodes every world invariant, capacity, identity, or ownership rule.

## Verification gate

- Static module boundaries prevent direct cross-subsystem mutable access.
- Integration tests prove that registered next state and intents are the only shared causal mutation route.
- Fault injection between evaluation and commit leaves Xi and world current state unchanged.
- Reordering producer execution does not change the accepted-intent stream.
- Rejected and conflicted intents and subsystem transitions are counted and inspectable.

## Revisit triggers

- A measured hot path cannot fit the transactional intent model without violating the frame budget.
- A subsystem can prove exclusive ownership of a state partition, no cross-partition observer requires same-phase visibility, and its local commit can still participate in the global tick transaction.
