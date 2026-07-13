---
title: VDM Cortex Status And Sources
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/vdm-cortex-engine/README.md
summary: Evidence ledger separating executable Cortex results, proposed designs, VDM target decisions, and open derivations.
---

# VDM Cortex Status And Source Map

## Claim classes

| Class | Meaning |
|---|---|
| Executable | Present in `cortex-example/qbl-engine-cp12/` and covered by its tests or audits |
| Proposed source | Described in the Cortex design packet but not present in the CP12 implementation |
| Accepted target | Direction accepted by this VDM architecture set; implementation remains planned |
| Open derivation | A load-bearing relation that must be derived and tested before it gains authority |
| Current reference | Behavior or state present in the Python `vdm_rt` and used as migration evidence |

## Executable Cortex evidence

The CP12 package currently demonstrates:

- autonomous transient `B > Q > L` selection inside retained local custody;
- no-work stability;
- one admitted local cause coupling Phase/Orthad and bounded world mutation;
- complete rollback when either participant fails;
- version-guarded pair and bounded regional active-frontier transactions;
- inactive-cell isolation;
- explicit fixed-width exhaustion and caller-provisioned exact retry;
- current-state snapshots with corruption rejection and continuation equality;
- independently streamable local snapshots without a world-wide save barrier.

These results support the transaction architecture. They do not demonstrate a
VDM connectome or entity-level Phase custody for neurons, edges, and walkers.

## Proposed Cortex source material

The following remain proposed design input:

- packed connectome storage;
- one canonical mutable record per undirected edge;
- epoch-marked sparse worksets;
- zero-allocation steady-state connectome stepping;
- deterministic concurrency over active partitions;
- complete journal and replay infrastructure beyond current local snapshots.

The proposed packed-connectome ADR is especially relevant, but it must not be
reported as shipped code.

## Accepted VDM target

This architecture set accepts:

- the VDM connectome as its authoritative world;
- neuron, edge, and walker as first-class entities;
- retained Phase custody per entity;
- sparse admitted causes and bounded active-frontier execution;
- atomic multi-entity transitions;
- learned state as the current retained entity-world configuration;
- device-opaque core and explicit sensorimotor coupling;
- no wall-clock authorship and no dense live scans.

## Open derivations

The architecture is not executable until these are closed:

1. Exact retained payload for neuron custody.
2. Exact retained payload for edge custody.
3. Exact retained payload for walker custody.
4. Phase/VDM admission relation for one entity and one multi-entity encounter.
5. Endogenous progression coordinate used by VDM dynamics.
6. Sparse closure rule that decides which neighboring entities participate.
7. Classification of SIE, SIE v2, ADC, B1, maps, and memory residue as causal or observational.
8. Dynamic entity creation and retirement law.
9. Persistence schema for the complete entity set and pending causes.
10. Differential evidence against accepted VDM traces.

## Source precedence

For this architecture family:

1. Phase Calculus and VDM native mathematical laws.
2. Executable Cortex CP12 behavior and negative controls.
3. These VDM-specific ADRs.
4. Current `vdm_rt` behavior and accepted run evidence.
5. Proposed Cortex design records.
6. Editorial analogy or implementation convenience.

Later entries cannot silently override earlier ones. A future Cortex revision may
replace CP12 evidence only through a named version and a reviewed mapping update.

