# Active Cortex architecture

**Authority:** sole active architecture tree  
**Baseline date:** 2026-07-18  
**Mathematical starting point:** the complete six-component lifted object  
**Current rule authority:** Orthad v1.3, ratified 2026-07-18

The implementation begins from
`LiftedState = (Xi, P, OmegaPlus, OmegaMinus, TransferPlusToMinus, TransferMinusToPlus)`.
The CP0 through CP20 local-axis kernel remains executable substrate and
regression evidence, not the current mathematical center of gravity.

## Accepted foundation

| ADR | Status | Decision |
|---|---|---|
| [ADR-0001](ADR-0001-canonical-source-authority.md) | Accepted | Establish source precedence and one active architecture root |
| [ADR-0002](ADR-0002-full-lifted-state-ownership.md) | Accepted | Give one kernel aggregate ownership of all six retained components |
| [ADR-0003](ADR-0003-atomic-primitive-execution.md) | Accepted | Make each internally selected primitive one atomic lifted-state tick |
| [ADR-0004](ADR-0004-exact-representation-and-reconstruction.md) | Accepted | Require exact reconstruction for every retained mathematical object |
| [ADR-0005](ADR-0005-persistence-and-residency.md) | Accepted | Extend snapshots without confusing residency with authority |
| [ADR-0006](ADR-0006-cortex-orthad-authority-boundary.md) | Accepted | Keep primitive choice and Orthad mutation outside Cortex scheduling |
| [ADR-0007](ADR-0007-world-admission-contract.md) | Accepted | Separate versioned world mappings from the Orthad recurrence |
| [ADR-0008](ADR-0008-migration-and-regression-gates.md) | Accepted | Preserve CP behavior while retiring proxy integration surfaces |
| [ADR-0009](ADR-0009-implementation-checkpoints.md) | Accepted | Define the `OI` implementation sequence and exit gates |

## Explicitly deferred proposals

These ADRs are accepted decisions not to adopt an optimization or policy yet.
Each records the evidence and negative controls required before a superseding
ADR may authorize it.

| ADR | Status | Deferred proposal |
|---|---|---|
| [ADR-0010](ADR-0010-defer-tiered-persistence-policy.md) | Accepted, deferred | Tier 0/1/2 per-cell persistence policy |
| [ADR-0011](ADR-0011-defer-zero-byte-generated-views.md) | Accepted, deferred | Zero-byte storage for relations, charts, and transfers |
| [ADR-0012](ADR-0012-defer-bit-window-selector-optimization.md) | Accepted, deferred | Bit-window selector fast path |
| [ADR-0013](ADR-0013-defer-world-query-whitelist.md) | Accepted, deferred | A fixed global Cortex query whitelist |

## Working documents

- [`IMPLEMENTATION_ROADMAP.md`](IMPLEMENTATION_ROADMAP.md) translates ADR-0009
  into reviewable deliverables.
- [`DECISION_INTAKE.md`](DECISION_INTAKE.md) records how Fable 5 observations
  entered the decision process without being promoted to architecture by copy.

New architecture decisions must be added here. Do not add active ADRs to the
historical trees or the nested Orchestra snapshot.
