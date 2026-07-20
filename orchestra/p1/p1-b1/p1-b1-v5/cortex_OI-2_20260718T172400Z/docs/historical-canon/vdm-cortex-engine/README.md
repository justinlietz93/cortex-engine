---
title: VDM Cortex Engine Architecture
status: draft
owner: runtime-core
source_authority: cortex-example/README.md
summary: Architecture index for rebuilding VDM as a Phase-custody world over first-class neuron, edge, and walker entities.
---

# VDM Cortex Engine Architecture

## Status

Accepted as a target direction. Implementation is planned, not present in the
live `vdm_rt` runtime.

This folder defines a future engine in which the VDM connectome is the
authoritative world. It does not claim that the independently developed Cortex
engine already implements VDM, and it does not make `cortex-example/` a live
runtime dependency.

## Core statement

```text
The VDM connectome is the world.

Neuron, edge, and walker are first-class entities.
Each entity owns retained Phase custody.
The learned model is the retained current state of that entity world.
```

Host cadence does not advance this world. Explicit admitted causes open bounded
local work. Participating entity states and topology consequences stage and
commit atomically. Inactive entities are not revisited merely because a host
loop ran.

## Architecture shape

```text
external physical world
  -> afferent and reafferent admitted causes
  -> VDM connectome world
       neuron entities
       edge entities
       walker entities
       bounded pending work
  -> efferent effect records
  -> external physical world
```

Phase Calculus supplies custody, admission, local progression, and commit
structure. VDM supplies the native transition laws of the connectome world.
IO and transduction couple that world to physical devices without importing
connectome internals.

## Truth boundaries

- `cortex-example/qbl-engine-cp12/` is executable evidence for admitted work,
  local Phase/Orthad custody, bounded active-frontier transactions, exact
  capacity failure, and local persistence.
- `cortex-example/xi_world_engine_docs_v4/` is design input. Some records are
  proposed and must not be cited as implemented.
- Current `vdm_rt` code and run artifacts are the semantic reference for VDM
  behavior that a replacement must classify, preserve, deliberately revise, or
  reject with evidence.
- These ADRs define the intended VDM/Cortex synthesis. They are not proof that
  the synthesis has been completed.

See [Status and source map](status-and-source-map.md) before using any claim from
this architecture family.

## Decision index

| ADR | Decision | State |
|---|---|---|
| [0001](adr/0001-connectome-is-the-world.md) | The VDM connectome is the authoritative world | Accepted target; planned |
| [0002](adr/0002-first-class-phase-custody-entities.md) | Neurons, edges, and walkers are first-class custody entities | Accepted target; underived payloads |
| [0003](adr/0003-admitted-cause-and-endogenous-progression.md) | Progression follows admitted causes, not host cadence | Accepted target; admission law open |
| [0004](adr/0004-bounded-sparse-active-frontiers.md) | Live work is bounded by sparse active frontiers | Accepted target; implementation planned |
| [0005](adr/0005-atomic-multi-entity-transactions.md) | Participating entity consequences commit atomically | Accepted target; implementation planned |
| [0006](adr/0006-learned-state-is-retained-world-state.md) | Learning is retained world state, not a separate archive | Accepted target; field audit open |
| [0007](adr/0007-derived-indices-and-single-authority.md) | Indices are derived and mutable state has one authority | Accepted target; storage design open |
| [0008](adr/0008-phase-and-vdm-native-math-authority.md) | Phase Calculus and VDM laws remain native authorities | Accepted target; coupling relation open |
| [0009](adr/0009-sensorimotor-and-physical-world-boundary.md) | Sensorimotor packets couple distinct worlds | Accepted target; route implementation open |
| [0010](adr/0010-current-state-persistence-and-replay.md) | Persistence stores current custody and causal residue | Accepted target; format open |
| [0011](adr/0011-dynamic-population-and-capacity.md) | Entity growth uses explicit capacity and exact retry | Accepted target; neurogenesis postponed |
| [0012](adr/0012-observation-effects-and-telemetry.md) | Observation and telemetry have no hidden authority | Accepted target; schema open |
| [0013](adr/0013-versioned-cortex-adoption.md) | Cortex evolves independently and is adopted by contract | Accepted target; integration version open |
| [0014](adr/0014-reference-migration-and-equivalence-gates.md) | Migration proceeds through reference traces and gates | Accepted target; execution not started |
| [0015](adr/0015-performance-evidence-and-model-time.md) | Performance claims require equal-work evidence | Accepted target; VDM benchmark missing |

## Supporting maps

- [Status and source map](status-and-source-map.md) separates executable,
  proposed, accepted-target, and open claims.
- [VDM RT mapping](vdm-rt-mapping.md) maps current runtime responsibilities to
  the proposed entity-world architecture without declaring premature deletion.

## Non-goals of this documentation batch

- Do not modify the live Python runtime.
- Do not vendor or synchronize the independently developed Cortex engine.
- Do not assign gameplay, neuron, motor, or physics meanings to transient
  `B/Q/L` receipts.
- Do not claim that Phase custody already replaces every VDM causal field.
- Do not implement neurogenesis, a new checkpoint format, or a new scheduler.

