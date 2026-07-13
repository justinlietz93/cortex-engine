# Xi World Data Engine Architecture Packet v4

## Status

**World-core architecture: retained and implementation-ready.**

**Xi/Phase Calculus integration: blocked as not yet derived.**

Version 3 incorrectly promoted the supplied RST/live-word harness into an authoritative 4/64-tick scheduler. That coupling is revoked in v4. The supplied executable remains useful as a deterministic legacy harness and ABI specimen, but it is not accepted as the true Xi transition law.

Read in this order:

1. `SEMANTIC_CORRECTION_RST_SCHEDULER.md`
2. `DECISION_STATUS.md`
3. `spec/WORLD_EXECUTION_CONTRACT_V0.md`
4. `spec/XI_INTEGRATION_BLOCKER.md`
5. `PERFORMANCE_ASSESSMENT.md`
6. `IMPLEMENTATION_PLAN.md`

The original v3 packet is retained under `legacy_rst_scaffold/` for provenance only. It is non-normative.


---

## File: `SEMANTIC_CORRECTION_RST_SCHEDULER.md`

# Semantic Correction: RST Scheduling Is Not Xi Authority

## Finding

The v3 packet made these claims normative:

- Xi advances exactly once per accepted world tick.
- kappa changes every four world ticks.
- carry articulation occurs every 64 world ticks.
- generation admission occurs on that carry.
- corridor refinement and window completion schedule later world work.
- 64 authoritative ticks per second are preferred because one carry then equals one second.

Those claims import the supplied RST/live-word executable's convenience grammar as the world's causal scheduler.

## Disposition

**Rejected.**

The RST/live-word cadence is not accepted as true Phase Calculus or the true Xi engine. It may be retained only as:

- a legacy deterministic harness;
- an ABI and FFI test target;
- provenance for the prior documentation;
- a comparative benchmark fixture.

It must not:

- define world time;
- advance once per world update by default;
- gate physics, environment, connectome, generation, persistence, or entity work;
- define a 4-step or 64-step causal rhythm;
- supply generation lineage for canonical world content;
- appear in durable world identity as if it were Xi truth.

## Hard stop

The lawful Xi transition/admission rule is **not yet derived in this packet**. No substitute scheduler is introduced.

Until the newer Phase Calculus/Xi proof is imported and translated into an executable contract, the world core must run without Xi mutation authority.

## Retained independent architecture

The correction does not revoke:

- Rust as the native substrate;
- fixed-capacity struct-of-arrays world storage;
- stable object identity and generational local handles;
- bounded typed mutation intents;
- immutable evaluation followed by validated atomic commit;
- explicit overflow and capacity behavior;
- next-boundary cross-zone messages;
- pointer-free canonical persistence;
- base/overlay separation where a lawful generator exists;
- packed connectome storage and sparse worksets;
- deterministic single-threaded reference execution;
- benchmark-gated SIMD and parallelism.


---

## File: `DECISION_STATUS.md`

# Decision Status After RST Scheduler Correction

## Retained

| Area | Status |
|---|---|
| Rust native implementation | Retained |
| Specialized world data stores | Retained |
| Struct-of-arrays active state | Retained |
| Stable object keys and generational handles | Retained |
| Typed mutation protocol | Retained |
| Atomic validate/commit boundary | Retained |
| Explicit capacity and overflow | Retained |
| Zone-local ownership and boundary messages | Retained |
| Canonical persistence and replay | Retained |
| Sparse worksets and packed connectome target | Retained |
| Deterministic single-threaded reference | Retained |

## Revoked or suspended

| Decision | Status | Reason |
|---|---|---|
| ADR 0018: phase-aligned 64 Hz Xi execution | Rejected | Imports RST cadence as Xi authority |
| One Xi transition per accepted world tick | Rejected | Arbitrary scheduler coupling |
| KappaBoundary every four world ticks | Rejected | Derived from legacy harness cadence |
| CarryArticulation every 64 world ticks | Rejected | Derived from legacy harness cadence |
| Generation admission on legacy carry | Rejected | World generation cannot depend on unearned Xi semantics |
| ADR 0015 activation lanes | Suspended | Lane meanings depend on the rejected semantic surface |
| ADR 0023 Xi-routed vertical slice | Reopened | Golden timeline is legacy-harness-specific |
| Xi corridor generator and golden surface | Quarantined | Deterministic fixture, not canonical Xi-generated world law |

## Normative precedence

For v4:

1. `SEMANTIC_CORRECTION_RST_SCHEDULER.md`
2. `spec/WORLD_EXECUTION_CONTRACT_V0.md`
3. `spec/XI_INTEGRATION_BLOCKER.md`
4. `spec/world_core_v0.toml`
5. retained world-core ADRs
6. all v3 material, which is provenance only


---

## File: `spec/WORLD_EXECUTION_CONTRACT_V0.md`

# World Execution Contract v0

## Status

Normative for the specialized world data engine core.

## 1. No imported Xi scheduler

The world core does not advance Xi once per world transition and does not use RST word position, modulo-4 kappa, modulo-64 carry, corridor steps, or window latches as scheduling authority.

## 2. Host cadence is operational, not causal

Rendering, input sampling, telemetry, and service loops may run at configured host rates. Their wall-clock cadence does not enter authoritative world identity.

A physics subsystem may use an explicit fixed integration quantum when its numerical law requires one. That quantum belongs to the physics contract. It is not Xi and is not justified by RST grammar.

## 3. Authoritative transitions

An authoritative transition occurs from an explicit admitted cause:

- ordered external input;
- a due domain-local numerical integration step;
- a bounded boundary message;
- unfinished authoritative work with a retained cursor;
- a lawful subsystem event;
- a future Xi event only after the Xi admission law is derived and versioned.

A transition may include several causes in one atomic commit. Cause order is canonical and recorded.

## 4. No-work behavior

If no authoritative cause is admitted, the world state does not advance merely to satisfy a scheduler. The host may continue rendering and polling without creating fake causal history.

## 5. Mutation custody

Subsystems evaluate immutable current state and emit bounded typed intents. Validation constructs a complete commit plan. No state, counter, subsystem root, or future Xi state becomes visible before the complete plan commits.

## 6. Deterministic replay

Replay is indexed by ordered authoritative transition records, not by assumed 4/64 Xi periods. Records contain the admitted causes, accepted intents, relevant subsystem versions, and resulting state digest.

## 7. Continuous processes

A continuous approximation must declare:

- integration quantum or error rule;
- accumulation type;
- rounding and saturation;
- catch-up policy;
- maximum admitted work;
- replay encoding.

No continuous process is silently reduced to a legacy Xi boundary.


---

## File: `spec/XI_INTEGRATION_BLOCKER.md`

# Xi Integration Blocker

## Status

**NOT YET DERIVED.**

## Missing executable contract

The packet does not currently contain a verified rule for:

- when a true Xi transition is admitted;
- what retained state the transition consumes;
- what exact state it produces;
- whether and how Q, B, L, R, S, or T participate;
- how an Orthad or lens custody changes the transition;
- which outputs are causal state versus projection;
- whether Xi may open world work;
- how Xi identity is persisted and replayed.

## Required evidence before integration

Xi may become authoritative only when the replacement package provides:

1. a precise state type;
2. a deterministic transition or admission relation;
3. executable positive fixtures;
4. negative controls that distinguish it from the RST convenience grammar;
5. a portable reference implementation;
6. a Lean 4 companion for load-bearing algebraic claims;
7. a notebook that reproduces the executable fixtures without importing expected outputs as literals;
8. an explicit mapping from Xi outputs to world intents that adds no hidden clock or scheduler.

## Permitted work before closure

The engine may build:

- the world state stores;
- mutation and commit machinery;
- persistence and replay;
- zone transfer;
- sparse environmental kernels;
- packed connectome storage;
- an inert `XiPort` interface whose only implementation returns `NotDerived`.

The legacy RST executable may remain in test tooling under a name that identifies it as a legacy harness rather than Xi authority.


---

## File: `PERFORMANCE_ASSESSMENT.md`

# Performance Assessment After Removing the RST Scheduler

## Verdict

The system still has a strong path to significant performance. The RST scheduler was not the source of that performance and removing it does not weaken the core design.

## Performance-bearing decisions that remain

1. **Packed struct-of-arrays state**
   - contiguous reads and writes;
   - reduced pointer chasing;
   - subsystem-specific hot fields.

2. **Fixed capacities and reusable buffers**
   - no allocator activity in steady-state authoritative work;
   - bounded latency and memory growth.

3. **Sparse worksets**
   - cost follows active entities, cells, edges, and unfinished work;
   - no required full-world scan for local changes.

4. **Typed staged mutation**
   - evaluators write contiguous intent buffers;
   - validation and commit can be batched and vectorized;
   - deterministic ordering does not require locks in the reference mode.

5. **Zone-local ownership**
   - bounded working sets;
   - direct neighbor exchange;
   - independent loading and eviction.

6. **Canonical packed persistence**
   - fast direct loads for compatible cache images;
   - no object graph reconstruction.

7. **Packed connectome target**
   - canonical edge records;
   - epoch-marked active sets;
   - removal of current cloning and tree allocation.

## Why removing the scheduler can improve performance

A forced world transition every host interval performs bookkeeping even when no causal state changed. A forced 4/64 lane schedule may also delay ready work or wake inactive subsystems.

The corrected model admits only real work and retains bounded cursors for unfinished work. This can reduce:

- empty transitions;
- lane checks and journal records with no semantic effect;
- polling of dormant zones;
- artificial event bursts at periodic boundaries;
- latency caused by waiting for an unrelated carry slot.

## What is not yet proved

No end-to-end implementation has yet demonstrated target-machine throughput. Performance claims must remain prospective until the benchmark bundle measures:

- transition latency percentiles;
- active-set scaling;
- allocations after warm-up;
- memory footprint;
- persistence bandwidth;
- zone transfer cost;
- connectome reference versus packed mode.

The current architecture is likely to be substantially faster and smaller than a general-purpose database/ECS stack for its intended workload, but that remains a benchmark claim rather than a completed result.


---

## File: `IMPLEMENTATION_PLAN.md`

# Corrected Implementation Plan

## Phase 0: World-core contracts

- implement IDs, coordinates, fixed-point types, capacities, and error enums;
- implement fixed-capacity struct-of-arrays zone and object stores;
- implement typed intents, validation, atomic commit, and state hashing;
- implement `XiPort` with production result `NotDerived`;
- prevent the legacy RST harness from linking into world mutation APIs.

**Exit gate:** deterministic one-zone transitions and replay with Xi disabled.

## Phase 1: Domain-admitted execution

- ordered external input admission;
- explicit local physics integration cause;
- boundary message admission;
- retained cursors for unfinished bounded work;
- no-work host iterations that do not alter world state.

**Exit gate:** host service/render rates do not change authoritative hashes.

## Phase 2: Persistence and multi-zone transfer

- canonical checkpoint and journal;
- packed disposable zone cache;
- atomic carried-object transfer groups;
- overlay compaction and reload.

**Exit gate:** save/load and zone-order permutations reproduce hashes.

## Phase 3: Connectome reference and packed redesign

- bounded observation and influence frames;
- current reference integration without Xi scheduling;
- packed edges, reusable scratch, sparse worksets;
- benchmark numeric and adjacency candidates.

**Exit gate:** zero general allocations after warm-up and accepted equivalence contract.

## Phase 4: True Xi integration

Blocked until `spec/XI_INTEGRATION_BLOCKER.md` is closed by the newer proof package.

When closed:

- implement the exact state and transition/admission law;
- add negative controls against the legacy RST scheduler;
- map lawful Xi outputs to typed world intents without importing time;
- version persistence and replay;
- add Lean 4 and notebook companions;
- benchmark actual Xi contribution separately from world-core performance.


---

## File: `adr/0024-reject-rst-scheduled-xi-coupling.md`

# ADR 0024: Reject RST-Scheduled Xi Coupling

## Status

Accepted. Supersedes ADR 0018 and suspends the Xi-specific portions of ADRs 0015 and 0023.

## Context

The supplied executable advances a live word, changes kappa every four transitions, and carries every 64 transitions. Version 3 aligned the authoritative game cadence to this behavior and routed generation and connectome work through those boundaries.

The RST/live-word grammar has since been identified as an agent convenience rather than the true Phase Calculus or Xi transition law.

## Decision

Do not use the RST/live-word executable as world scheduling authority.

Keep world execution and Xi execution separate until the true Xi contract is derived. The world core advances only from explicitly admitted domain causes. Host cadence remains non-authoritative. Xi integration returns `NotDerived` in the reference build.

## Consequences

### Benefits

- removes an arbitrary 4/64 scheduler;
- prevents legacy scaffolding from becoming permanent world semantics;
- preserves the specialized data-engine implementation path;
- avoids generating canonical content from an unearned Xi law;
- permits event-driven and sparse execution without fake transitions.

### Costs

- prior Xi timelines and generator fixtures are no longer acceptance criteria;
- Xi-specific work suppression cannot yet be claimed;
- the first vertical slice must demonstrate the world core independently;
- lawful Xi integration waits for the newer proof package.

## Verification

- no normative source contains `carry_period_ticks` or `kappa_period_ticks`;
- no authoritative transition is created solely because a host timer fired;
- the legacy harness cannot mutate world state through production APIs;
- replay remains identical across host render/service rates;
- world-core benchmarks run with Xi disabled and report it as `not_yet_derived`.
