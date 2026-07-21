# ADR 0012: Allocation, Memory, and Active-Work Budgets

## Status
Proposed

## Context

The target machine has 8 GB RAM, but the engine should not treat all available memory as its budget. Stable frame latency also depends on avoiding unbounded allocation, cloning, full-state scans, and container growth in hot paths.

The current connectome allocates during `step` through clones, temporary vectors and sets, and dynamic adjacency changes. The Xi kernel performs no allocation. The future world store does not yet exist.

The largest performance opportunity is not making every kernel branchless. It is reducing the amount of work that runs at all. Xi phase routing can keep expensive lanes dormant outside their meaningful articulation, corridor, or completion windows.

## Decision

Define measured memory, allocation, and active-work budgets per subsystem.

Make these final hot-path targets:

- zero general heap allocation after warm-up;
- no avoidable full-state clone;
- no full-world scan when the semantic active set is sparse;
- fixed or explicitly bounded dynamic capacity;
- Xi-routed execution of expensive subsystem lanes;
- canonical packed layouts for hot state;
- predictable overflow and deferral behavior.

Allow bounded pools, reusable scratch arenas, fixed-capacity queues, and scheduled maintenance allocation outside the measured authoritative tick when necessary.

Do not impose branchlessness, fixed-point conversion, SIMD, or assembly rewrites without measurement and semantic equivalence tests.

## Invariants

- Every active subsystem reports owned capacity and used count.
- Every execution lane reports eligible work, executed work, deferred work, and skipped work.
- Capacity growth is explicit and observable.
- Steady-state tick allocation count is measured.
- Allocation failure and capacity exhaustion have deterministic behavior.
- Peak resident memory is tested on the target machine.
- Debug instrumentation can be disabled without changing authoritative outcomes.
- Optimization cannot silently change Xi event order, route-table semantics, or authoritative hashes.

## Initial budget envelope

These are planning ceilings, not performance claims:

| Category | Initial ceiling |
|---|---:|
| Authoritative active world state | 96 MB |
| Connectome causal state and scratch | 64 MB |
| Persistence staging and journal buffers | 32 MB |
| Projection/render snapshot | 128 MB |
| Runtime, code, stacks, and miscellaneous arenas | 64 MB |
| Total engine-owned target | 384 MB |

The ceilings should be reduced or redistributed after real fixtures exist. They intentionally leave substantial memory to the OS, graphics stack, file cache, tools, and future renderer.

## Optimization order

The default priority is:

1. remove connectome cloning and per-step allocation;
2. replace nested adjacency records with packed canonical edge storage;
3. reduce duplicated state algebraically where semantics permit;
4. replace full scans with sparse epoch-marked worksets;
5. cache invariant edge and topology quantities;
6. encode deterministic order in storage and intent lanes;
7. use pointer-free packed zone blocks for direct loading;
8. use Xi phase routing to suppress inactive subsystem work;
9. profile numeric width, transcendental cost, SIMD, and fixed-point candidates;
10. add hand-written assembly only where a measured hot loop remains and a reference implementation exists.

This order targets memory traffic and unnecessary work before instruction-level tuning.

## Detailed design

Required instrumentation:

- global allocation counter in benchmark builds;
- subsystem high-water marks;
- capacity-exhaustion counters;
- per-phase and per-lane scratch usage;
- Xi lane duty cycle and skip ratio;
- active-set size versus total configured state;
- resident-set sampling;
- fixture-defined active entity, cell, edge, and zone counts.

The connectome optimization path is specified in ADR 0016. The Xi activation model is specified in ADR 0015.

## Consequences

### Benefits

- Memory and latency claims become auditable.
- Hidden per-tick growth is detected early.
- Xi reduces work by semantic inactivity rather than arbitrary throttling.
- The design remains viable on constrained hardware.
- Pools and arenas can be sized from evidence.

### Costs and risks

- Fixed capacities can reject legitimate bursts.
- Overly strict early budgets can distort architecture.
- Custom allocators and pools add complexity if introduced before profiling.
- Phase gating can concentrate work at event boundaries if budgets are not explicit.

## Alternatives considered

### Permit ordinary heap allocation everywhere

Rejected for final hot paths because latency and growth become difficult to bound.

### Ban all allocation process-wide after startup

Rejected because checkpointing, tools, loading, and rare maintenance operations may reasonably allocate outside the real-time phase.

### Run every subsystem every tick and optimize instructions later

Rejected because the engine would spend cycles on semantically inactive work and would fail to use Xi's strongest performance contribution.

### Require every kernel to be branchless

Rejected because predictable branches can be cheaper than unconditional work. Branch removal requires measured misprediction or vectorization value.

### Use all available RAM as cache

Rejected because the target machine must coexist with the operating system and other applications.

## Verification gate

- Baseline allocation trace exists for every tick phase and execution lane.
- Steady-state world core reaches zero general allocations after warm-up.
- Connectome allocation reduction is measured against the reference implementation.
- Inactive Xi lanes perform no kernel work.
- Lane budgets cap carry and window event bursts deterministically.
- Peak memory stays below accepted ceilings under the named fixture.
- Any fixed-point, SIMD, or assembly optimization matches the reference semantic trace.

## Revisit triggers

- Real content requires a different budget distribution.
- The renderer or operating environment imposes a smaller practical ceiling.
- A bounded allocator produces worse latency than the system allocator for the measured workload.
- Xi lane duty cycle is too high to provide meaningful work suppression for a selected subsystem.
