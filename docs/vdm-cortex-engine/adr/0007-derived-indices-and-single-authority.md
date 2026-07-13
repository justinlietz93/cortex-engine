---
title: ADR 0007 Derived Indices And Single Authority
status: draft
owner: runtime-core
source_authority: cortex-example/xi_world_engine_docs_v4/retained/0016-packed-connectome-and-sparse-worksets.md
summary: Keeps entity custody authoritative while making adjacency and lookup structures reconstructable indices.
---

# ADR 0007: Derived Indices And Single Authority

## Status

Accepted as target architecture. Exact packed layouts remain open.

## Context

Duplicated undirected edge records, nested adjacency containers, active-edge
snapshots, and parallel topology counters create synchronization and memory
traffic. An edge entity already provides one natural owner for bond state.

## Decision

Each edge entity SHALL own one canonical mutable bond record. Adjacency,
endpoint-to-edge lookup, active membership, and storage-location lookup SHALL be
derived indices or explicitly identified caches.

```text
authoritative edge entity
  endpoint_a
  endpoint_b
  retained Phase custody
  retained native bond payload

derived index
  neuron_id -> compact edge_id references
```

## Invariants

- An undirected edge never has two mutable bond states.
- Index entries contain references, not duplicated authority.
- Compaction may move storage but cannot change stable identity.
- Rebuilding indices from authoritative entities reproduces the same lookup surface.
- Index update becomes visible atomically with entity creation or retirement.
- Derived counts and fingerprints cannot become hidden causal inputs.
- Free lists or equivalent bounded indices replace capacity-wide free-slot scans.

## Consequences

- Checkpoints may omit lookup buckets and adjacency offsets when reconstruction is deterministic.
- Dynamic topology requires explicit overlay, free-list, and compaction policies.
- Read-only projections can choose layouts suited to analysis without changing the live world.

## Acceptance gate

Destroy all derived indices, rebuild them from retained entities, and continue
through the same admitted causes with identical authoritative results.

