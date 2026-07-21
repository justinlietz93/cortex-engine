---
title: ADR 0002 First Class Phase Custody Entities
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/status-and-source-map.md
summary: Makes neurons, edges, and walkers independent entities with retained Phase custody.
---

# ADR 0002: First-Class Phase-Custody Entities

## Status

Accepted as target architecture. Exact custody payloads remain open derivations.

## Context

Compressing the connectome into node state plus an adjacency container obscures
independent continuation. An edge can carry learned bond state. A walker can
carry position and traversal state. Neither is merely an attribute of a neuron.

CP12 proves retained Phase/Orthad custody at local-cell granularity. It does not
yet prove custody attached to each VDM entity.

## Decision

Neuron, edge, and walker SHALL be first-class entities with stable identity,
generation/version information, and retained Phase custody.

```text
NeuronEntity = identity + Phase custody + native neuronal payload
EdgeEntity   = identity + endpoint identities + Phase custody + native bond payload
WalkerEntity = identity + current location + Phase custody + native traversal payload
```

Entity kind selects a native payload and lawful transition surface. It does not
assign an imported ML role or a transient `B/Q/L` meaning.

## Invariants

- An edge has one authoritative mutable record.
- A walker is not reconstructed from telemetry after every traversal.
- Entity identity is stable across storage movement and compaction.
- Retirement invalidates stale handles through generation or version checks.
- Entity payloads contain only state with continuation authority.
- Unused capacity is allocation slack, not a population of dormant entities.

## Open payload questions

- Which neuron values, velocities, debts, traces, and gates alter continuation?
- Which edge values, plasticity traces, and phase fields are independent of endpoints?
- Which walker position, direction, carried signal, memory, and traversal fields are causal?

## Acceptance gate

The first executable fixture must prove independent save/load/continue equality
for one entity of each kind and stale-handle rejection after retirement/reuse.

