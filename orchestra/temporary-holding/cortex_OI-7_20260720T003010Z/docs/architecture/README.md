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
| [ADR-0003](ADR-0003-atomic-primitive-execution.md) | Accepted, amended | Compute every component from one immutable pre-tick state and the primitive `Xi_t` self-emits |
| [ADR-0004](ADR-0004-exact-representation-and-reconstruction.md) | Accepted | Require exact reconstruction for every retained mathematical object |
| [ADR-0005](ADR-0005-persistence-and-residency.md) | Accepted | Extend snapshots without confusing residency with authority |
| [ADR-0006](ADR-0006-cortex-orthad-authority-boundary.md) | Accepted | Keep primitive choice and Orthad mutation outside Cortex scheduling |
| [ADR-0007](ADR-0007-world-admission-contract.md) | Accepted | Separate versioned world mappings from the Orthad recurrence |
| [ADR-0008](ADR-0008-migration-and-regression-gates.md) | Accepted | Preserve CP behavior while retiring proxy integration surfaces |
| [ADR-0009](ADR-0009-implementation-checkpoints.md) | Accepted | Define the `OI` implementation sequence and exit gates |

## Accepted OI-1 implementation decisions

These decisions close the representation and execution questions that must not
remain open when OI-1 coding begins.

| ADR | Status | Decision |
|---|---|---|
| [ADR-0014](ADR-0014-canonical-lifted-state-fingerprint-encoding.md) | Accepted | Fingerprint the normalized logical six-component state with versioned SHA-256 encoding |
| [ADR-0015](ADR-0015-exact-arithmetic-backend.md) | Accepted | Use an internal arbitrary-width exact backend with transactional provisioning semantics |
| [ADR-0016](ADR-0016-orthad-runner-execution-semantics.md) | Accepted | Let the runner request ticks without supplying operators or host facts to recurrence |

## Accepted OI-2 implementation decisions

| ADR | Status | Decision |
|---|---|---|
| [ADR-0017](ADR-0017-exact-lifted-view-query-contract.md) | Accepted | Expose exact, typed, version-bound point, relation, chart, and transfer observations without query-side mutation |

## Accepted OI-3 implementation decisions

| ADR | Status | Decision |
|---|---|---|
| [ADR-0018](ADR-0018-exact-lifted-state-snapshot-and-residency.md) | Accepted | Persist and restore the complete logical lifted state, append it after an unchanged CP12 prefix, and keep residency operational rather than authoritative |

## Accepted OI-4 implementation decisions

| ADR | Status | Decision |
|---|---|---|
| [ADR-0019](ADR-0019-cortex-read-port-capability-boundary.md) | Accepted | Give Cortex a version-bound exact read capability whose production dependency graph cannot reach Orthad execution or persistence |

## Accepted OI-5 mechanism decisions

| ADR | Status | Decision |
|---|---|---|
| [ADR-0020](ADR-0020-versioned-world-admission-mechanism.md) | Accepted | Implement transactional versioned admission with an empty production registry until a concrete domain mapping is separately ratified |

## Accepted OI-6 release decisions

| ADR | Status | Decision |
|---|---|---|
| [ADR-0021](ADR-0021-deep-validation-and-release-gate.md) | Accepted | Require independent billion-tick aggregate reproduction, full regression, non-authoritative performance characterization, and a deterministic release manifest |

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
- [`../OI1_IMPLEMENTATION_REPORT_20260718.md`](../OI1_IMPLEMENTATION_REPORT_20260718.md)
  records the concrete OI-1 implementation and completed M1 evidence.
- [`../OI2_IMPLEMENTATION_REPORT_20260718.md`](../OI2_IMPLEMENTATION_REPORT_20260718.md)
  records the concrete OI-2 exact-view implementation and M2 validation
  status.
- [`../OI3_IMPLEMENTATION_REPORT_20260718.md`](../OI3_IMPLEMENTATION_REPORT_20260718.md)
  records the accepted OI-3 persistence and residency implementation and M3
  evidence.
- [`../OI4_IMPLEMENTATION_REPORT_20260718.md`](../OI4_IMPLEMENTATION_REPORT_20260718.md)
  records the accepted OI-4 Cortex read-port implementation and M4 evidence.
- [`../OI5_IMPLEMENTATION_REPORT_20260718.md`](../OI5_IMPLEMENTATION_REPORT_20260718.md)
  records the OI-5 admission mechanism, negative controls, and deliberately
  empty production registry.
- [`../OI6_IMPLEMENTATION_REPORT_20260718.md`](../OI6_IMPLEMENTATION_REPORT_20260718.md)
  records the deep validation and release-sealing layer.
- [`../OI6_DEEP_ORACLE_REPORT_20260718.md`](../OI6_DEEP_ORACLE_REPORT_20260718.md)
  fixes the exact M7 aggregate fields and checkpoint artifacts.
- [`../OI6_PERFORMANCE_CHARACTERIZATION_20260718.md`](../OI6_PERFORMANCE_CHARACTERIZATION_20260718.md)
  separates compact-oracle throughput from full lifted-state observations.

New architecture decisions must be added here. Do not add active ADRs to the
historical trees or the nested Orchestra snapshot.
