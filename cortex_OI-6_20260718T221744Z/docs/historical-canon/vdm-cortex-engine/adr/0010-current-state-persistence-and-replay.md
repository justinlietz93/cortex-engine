---
title: ADR 0010 Current State Persistence And Replay
status: draft
owner: runtime-core
source_authority: cortex-example/qbl-engine-cp12/docs/COMBINED_LOCAL_CELL_PERSISTENCE.md
summary: Persists current entity custody and bounded causal residue without retaining disposable history as model state.
---

# ADR 0010: Current-State Persistence And Replay

## Status

Accepted as target architecture. The VDM entity snapshot format is not selected.

## Context

CP12 demonstrates exact current-state persistence, corruption rejection,
destroy/load/continue equality, and independent local-cell streaming. The VDM
world requires the same semantic guarantees over heterogeneous entities.

## Decision

A canonical VDM world snapshot SHALL persist only state required for lawful
continuation:

- live entity identities, kinds, generations, and versions;
- retained Phase custody for each entity;
- native causal payloads for neurons, edges, and walkers;
- canonical endpoint identities for edge entities;
- bounded pending admitted work;
- schema, numeric, Phase, VDM, and configuration identities;
- the local commit boundaries required for stale-work rejection.

Derived indices, scratch, unused capacity, diagnostic fingerprints, primitive
words, and telemetry history SHALL NOT become authoritative snapshot state.

## Invariants

- Decode validates complete state before publication.
- Corruption and unsupported versions fail explicitly.
- Failed load leaves the destination unchanged.
- Save/load/continue equals uninterrupted continuation for the same admitted causes.
- Local partitions may be snapshotted without a world-wide cadence barrier when no transaction crosses them.
- A snapshot cannot claim durability for omitted causal reducer state.
- Replay uses ordered admitted causes and committed transition identities, not assumed host ticks.

## Migration requirement

Existing H5 engrams remain reference artifacts. A future importer must either
produce a complete target snapshot with declared semantic mapping or reject the
source. Partial silent loading is forbidden.

## Acceptance gate

Maintain golden fixtures for uninterrupted, split checkpoint, corruption,
truncation, stale version, independent partition, and schema migration cases.

