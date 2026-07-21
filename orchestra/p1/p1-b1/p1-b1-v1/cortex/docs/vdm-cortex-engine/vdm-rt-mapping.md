---
title: VDM RT To Cortex Mapping
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/README.md
summary: Responsibility map from the current Python runtime to the proposed Phase-custody connectome world.
---

# VDM RT To Cortex Mapping

## Purpose

This map preserves capabilities while changing ownership. It is not a deletion
list. Each current subsystem must be traced to a target authority before its
implementation can be retired.

## Runtime responsibility map

| Current surface | Current responsibility | Proposed target | Required determination |
|---|---|---|---|
| `SparseConnectome.W` | Per-neuron dynamic values | Neuron custody payloads | Exact VDM state and numeric contract |
| `SparseConnectome.adj` | Neighbor lookup and current topology | Derived adjacency index over edge entities | Which edge fields have continuation authority |
| Sparse maintenance | Candidate sampling, edge replacement, pruning, bridging | Staged edge-entity intents over active frontiers | Sparse proposal and conflict law |
| Void equations | Alpha/Omega state change | Native neuron/edge transition functions | Endogenous progression argument |
| Void walkers | Bounded local traversal and observations | Walker entities with retained custody | Walker lifecycle and carried causal state |
| `AnnounceBus` | Observation transport | Bounded committed effect/observation stream | Delivery, overflow, and replay contract |
| ADC | Territory and boundary folding | Derived projection or causal reducer custody | Identify future-influencing residue |
| SIE | Global drive and valence | Entity-local or bounded reducer custody | Preserve timing and ownership relationship |
| SIE v2 | Per-neuron intrinsic reward state | Neuron custody or sparse reducer state | Remove full-vector dependence without changing law |
| B1 | Topology-change detection | Committed projection or causal detector residue | Decide whether it can affect future transitions |
| Void maps | Bounded activity projections and steering fields | Derived indices or explicit entity fields | Separate telemetry from steering authority |
| Memory field/map | Activity-dependent retained and projected memory | Entity custody for causal residue; projection otherwise | Prove each retained field is necessary |
| Runtime metrics | Repeated global derivation | Transaction receipts and offline projections | Remove live dense scans |
| `CoreEngine` seam | Event folding and transitional ownership | No parallel authority; typed reducers behind transaction boundary | Eliminate duplicate ownership after parity |
| Engram H5 | Current connectome and subsystem persistence | Versioned entity-world snapshot/import path | Exact migration and replay equivalence |
| UTE | Inbound receptor queue | Afferent admitted-cause boundary | Stable packet and ordering contract |
| UTD | Outbound actuation boundary | Committed effect delivery | Delivery receipt and reafference identity |
| Motor traces | Efference/afference/witness telemetry | Non-authoritative committed observation records | Preserve pairing without feedback authority |
| Host loop | Polling, pacing, sequencing, logging | Operational service loop only | Remove causal authority from cadence |

## Target interaction

```text
UTE or reafference packet
  -> admitted cause
  -> walker/neuron/edge active frontier
  -> native Phase + VDM staged transitions
  -> topology and actuator intents
  -> atomic commit
  -> observations, telemetry, and UTD effects
```

## Ownership rule

No current class is preserved merely because its name is familiar. No current
capability is removed merely because its implementation is tangled. The target
must identify:

1. the entity or boundary that owns the capability;
2. the minimum retained causal state;
3. derived and observational outputs;
4. failure and capacity behavior;
5. equivalence evidence or a deliberate semantic revision.

