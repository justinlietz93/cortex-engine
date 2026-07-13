---
title: ADR 0013 Versioned Cortex Adoption
status: draft
owner: runtime-core
source_authority: cortex-example/README.md
summary: Keeps Cortex development independent while admitting reviewed versions into the VDM architecture by contract.
---

# ADR 0013: Versioned Adoption Of The Independent Cortex Engine

## Status

Accepted as target integration policy.

## Context

The Cortex engine will continue to be developed and refined separately. The
`cortex-example/` directory is a current vision and evidence snapshot, not a
promise that file paths, schemas, crate names, or implementation details are
stable.

Copying its internals into `vdm_rt` would create two drifting engines. Treating
every future Cortex change as automatically authoritative would also bypass VDM
semantic review.

## Decision

VDM SHALL adopt Cortex capabilities through named, versioned contracts and
evidence, not source-tree synchronization.

Each adoption record must state:

- Cortex source revision and accepted checkpoint;
- executable behavior relied upon;
- proposed behavior deliberately not relied upon;
- VDM-specific mapping and deviations;
- ABI, schema, numeric, and persistence versions;
- negative controls retained across the adoption;
- migration impact on prior VDM snapshots and traces.

## Invariants

- `cortex-example/` is not imported by the live runtime.
- A proposed Cortex ADR is not implementation evidence.
- A newer Cortex revision does not silently supersede an accepted VDM mapping.
- VDM-specific entity semantics remain in this architecture family.
- Shared low-level contracts may be reused without collapsing repository ownership.
- Integration can be paused at a known accepted Cortex checkpoint.

## Consequences

- Cortex can improve without being constrained by the current Python runtime.
- VDM can consume mature execution machinery while preserving its own laws.
- The example snapshot may later move to `docs/sources/` or an external reference
  without changing these decisions.

## Acceptance gate

The first code adoption requires a manifest naming exact source identity,
capabilities, versions, tests, and unsupported surfaces.

