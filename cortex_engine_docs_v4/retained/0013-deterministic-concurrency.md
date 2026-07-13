# ADR 0013: Deterministic Concurrency Through Phase Lanes and Partitioned Evaluation

## Status
Proposed

## Context

Local interactions make parallel evaluation possible, but not automatic. Neighbor access, dynamic graph edits, entity transfers, and aggregate reductions can all create races or order-dependent floating-point results.

The existing connectome implementation is sequential and mutates adjacency lists during its step. It cannot be labeled trivially lock-free without redesign.

Xi phase routing adds a useful outer partition. Only active execution lanes need workers. Within a lane, work can be partitioned by stable zone, field range, or graph page. The lane structure can also remove the need for one global intent sort if each lane and partition emits records in canonical local order.

## Decision

Implement and retain a single-threaded reference mode. Add parallelism only through:

- versioned Xi execution lanes;
- deterministic partitions inside active lanes;
- worker-local staging buffers;
- structurally canonical lane and partition order;
- exact or explicitly ordered reductions.

## Invariants

- Workers do not directly mutate shared authoritative state during evaluation.
- Inactive Xi lanes create no worker tasks.
- Partition assignment depends on stable IDs, not work-stealing order.
- Reductions use canonical order or exact integer accumulation.
- Dynamic topology edits are staged and merged.
- Thread count does not alter Xi state, lane activation, accepted intents, or authoritative hashes.
- The single-threaded implementation remains available for diagnosis.

## Detailed design

Initial partitioning unit: zone. Within a zone, selected dense field kernels may partition by fixed contiguous ranges. Connectome pages may be partitioned only after ADR 0016 establishes canonical edge ownership and staged topology edits.

Each worker emits:

- local next-state pages or deltas;
- mutation intents;
- boundary messages;
- metrics with deterministic aggregation fields.

The runtime orders results by:

```text
Xi lane order
  -> target zone
    -> stable partition
      -> target ID
        -> intent kind
          -> source ID
            -> local sequence
```

Where producers already emit canonical local order, merge is concatenation. A fallback stable sort remains available for correctness and diagnostics.

Floating-point reductions in the connectome require special handling. Options include:

- keep the connectome sequential initially;
- use a fixed reduction tree;
- migrate aggregate calculations to exact or fixed-point forms;
- journal causal outputs if only D1 replay is required.

## Consequences

### Benefits

- Correctness does not depend on scheduler behavior.
- Xi prevents workers from being scheduled for inactive causal lanes.
- Canonical structure can replace part of the global merge cost.
- Parallel speedup can be compared to a trusted reference.
- Race detection and replay have clear expectations.

### Costs and risks

- Static partitions may load-balance poorly.
- Canonical concatenation requires disciplined producer order.
- Exact deterministic reductions can cost more than unconstrained parallel reductions.
- Phase events can create temporary imbalance across lanes.

## Alternatives considered

### Shared mutable state with locks

Rejected because lock acquisition order and in-place visibility can alter results.

### Work stealing with arbitrary merge order

Rejected for authoritative mutations unless outputs are proven fully order-independent.

### Parallelize inactive and active lanes uniformly

Rejected because it wastes scheduling overhead and discards Xi's sparse activation value.

### Parallelize immediately

Rejected because it would complicate the world model before reference replay exists.

## Verification gate

- 1, 2, and 4 worker executions produce identical Xi traces, lane traces, accepted intents, and state hashes.
- Thread sanitizer or equivalent race checks pass where available.
- Parallel speedup and scheduling overhead are measured on the target machine.
- Inactive lanes allocate no tasks.
- Single-threaded reference remains within source parity.

## Revisit triggers

- Static partition imbalance prevents useful speedup.
- A field update is proven mathematically commutative and can use a cheaper merge.
- Target hardware remains too small for threading overhead to pay off.
