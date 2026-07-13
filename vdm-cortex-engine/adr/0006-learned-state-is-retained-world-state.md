---
title: ADR 0006 Learned State Is Retained World State
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/adr/0002-first-class-phase-custody-entities.md
summary: Defines VDM learning as changes to retained entity custody rather than a separate memory archive.
---

# ADR 0006: Learned State Is Retained World State

## Status

Accepted as target architecture. Current runtime fields still require a
continuation-authority audit.

## Context

The current runtime contains overlapping histories, previous-value arrays,
maps, reducer caches, metric snapshots, event records, and checkpoint adapters.
Some alter future behavior; others reconstruct or report what already happened.

Phase custody retains the current lawful result of prior transitions. The event
or primitive that caused a committed change need not remain authoritative after
its consequence is embodied in current custody.

## Decision

The learned VDM model SHALL be the current retained state of the complete neuron,
edge, and walker entity collection plus bounded pending causal work.

There SHALL be no separate general-purpose memory archive inside the live
connectome world.

Every retained field must be classified as:

| Class | Rule |
|---|---|
| Authoritative custody | Its value can change a future transition |
| Reconstructable index/cache | It can be rebuilt without semantic loss |
| Scratch | It exists only during one bounded evaluation |
| Observation | It reports a committed event and cannot affect continuation |

## Invariants

- A field is not retained merely because analysis finds it useful.
- Historical telemetry is not model memory.
- Primitive words and complete event histories have no continuation authority.
- If a plasticity trace, habituation value, territory, map value, or detector
  residue changes future behavior, its minimal causal residue must have an
  explicit custody owner.
- Phase custody cannot be claimed to replace a VDM field until derivability is proven.
- Snapshot restoration recreates future behavior, not merely visible metrics.

## Consequences

- SIE, SIE v2, ADC, B1, maps, and memory fields are classified field by field.
- Duplicate state holders can be removed after equivalence evidence exists.
- Logs can become richer without increasing authoritative world state.
- The retained model can be substantially smaller than current runtime history.

## Acceptance gate

Produce a machine-readable state inventory in which every current retained field
has one class, one owner, and one continuation test.

