---
title: ADR 0004 Bounded Sparse Active Frontiers
status: draft
owner: runtime-core
source_authority: cortex-example/qbl-engine-cp12/docs/REGIONAL_ACTIVE_FRONTIER_TRANSACTION.md
summary: Requires live VDM work to scale with participating entities and explicit boundary effects.
---

# ADR 0004: Bounded Sparse Active Frontiers

## Status

Accepted as target architecture. The sparse closure and storage implementation
remain planned.

## Context

The current Python connectome performs capacity-wide node work and repeated edge
traversals even when the semantically relevant activity is local. Cortex proves
bounded participant-frontier commits, while its packed-connectome design remains
proposed.

## Decision

Every live VDM transition SHALL name or derive a bounded active frontier of
participating neuron, edge, and walker entities.

A frontier begins from admitted causes and expands only through a native,
bounded closure rule. Nonparticipants are neither evaluated nor copied.

Named sparse worksets may include:

- stimulated entities;
- encountered entities;
- unsettled entities;
- topology proposals;
- nonzero-velocity entities;
- retained unfinished work.

## Hard prohibitions

- No per-transition scan over all neuron capacity.
- No per-transition scan over all edge capacity.
- No dense adjacency matrix.
- No free-slot search across full capacity in the hot path.
- No global metric scan disguised as transition input.
- No telemetry helper may trigger a live full-world scan.

Offline analysis may scan snapshots because it has no transition authority.

## Invariants

- Work is proportional to the admitted frontier plus explicit boundary effects.
- Membership and iteration order are deterministic.
- Capacity exhaustion is explicit.
- Topology edits are staged and become visible only at commit.
- Sparse workset storage performs no general allocation after warm-up.

## Acceptance gate

Fixtures with equal active frontiers and increasing inactive capacity must show
bounded transition work independent of total capacity.

