---
title: ADR 0001 Connectome Is The World
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/README.md
summary: Establishes the VDM connectome as the authoritative world of the future engine.
---

# ADR 0001: The VDM Connectome Is The World

## Status

Accepted as target architecture. Implementation is planned.

## Context

The current runtime treats the connectome as one subsystem inside a host-owned
loop surrounded by parallel state holders, reducers, caches, metrics, and
persistence adapters. This creates overlapping ownership and repeated work.

The Cortex architecture demonstrates an authoritative world whose state changes
only through admitted causes and atomic commits. For the VDM engine, that world
is not a generic game or object world. It is the connectome itself.

## Decision

The future VDM Cortex engine SHALL treat the complete connectome entity
collection as its authoritative world state.

The world contains:

- every live neuron entity and its retained custody;
- every live edge entity and its retained custody;
- every live walker entity and its retained custody;
- bounded pending admitted work that can affect continuation;
- canonical identity and version information required for lawful interaction.

The current Cortex actor/item/health/kinematics schema is not the VDM world
schema and SHALL NOT be imported as connectome ontology.

## Invariants

- No second module owns a competing copy of connectome causal state.
- A host loop, logger, metric, or UI cannot advance the world.
- The world may be partitioned operationally without changing entity identity.
- A storage zone or cell is not automatically a neuron, semantic region, or
  hierarchy level.
- External physical state remains a separate world coupled by explicit packets.

## Consequences

- Learning becomes world-state evolution rather than a separate training path.
- Persistence of the learned model becomes persistence of current world state.
- Runtime orchestration becomes operational rather than causal.
- Existing capabilities must be remapped by authority, not copied wholesale.

## Acceptance gate

A minimal world fixture contains one neuron, one edge, and one walker entity,
round-trips their current state, and changes none of them under `NO_WORK`.

