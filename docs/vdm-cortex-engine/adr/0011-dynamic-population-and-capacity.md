---
title: ADR 0011 Dynamic Population And Capacity
status: draft
owner: runtime-core
source_authority: docs/roadmap/sparse-neurogenesis/TODO.md
summary: Defines neuron, edge, and walker population changes as explicit entity lifecycle transactions with deterministic capacity handling.
---

# ADR 0011: Dynamic Population And Explicit Capacity

## Status

Accepted as target architecture. Dynamic population implementation remains
postponed until the entity and transaction kernels are proven.

## Context

The current runtime fixes `N` and backing arrays at construction. The intended
VDM system requires lawful growth and retirement without dense scans, hidden
allocation, duplicated transitions, or partial topology publication.

Cortex CP11 demonstrates an applicable capacity pattern: report exact demand,
let the caller provision, and retry the same admitted cause without committing it
twice.

## Decision

Creation and retirement of neuron, edge, and walker entities SHALL occur through
typed lifecycle intents inside atomic transactions.

Capacity exhaustion SHALL be explicit and deterministic. A caller may provision
a new bounded page, compact eligible storage, defer the cause as bounded retained
work, or reject it according to a named policy.

## Invariants

- Unused capacity is not a population of entities.
- Entity creation consumes identity exactly once after successful commit.
- Provisioning failure changes no entity or topology state.
- Retrying an admitted cause cannot duplicate its effects.
- Retirement invalidates stale handles.
- Edge retirement is coordinated with endpoint/index updates.
- No hot-path free-slot or culling decision scans total capacity.
- Growth policy must use Phase Calculus and VDM-native evidence before generic ML objectives.

## Postponed questions

- Which VDM condition lawfully admits neuron creation or retirement?
- Which edge and walker lifecycle rules follow from that condition?
- How are custody and causal residue initialized for a new entity?
- What boundary effects are required when an active entity is retired?

## Acceptance gate

After the fixed-population entity kernel passes equivalence, test create,
capacity fault, exact retry, stale handle, retirement, checkpoint, and replay
without any total-capacity scan.

