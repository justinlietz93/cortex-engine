---
title: ADR 0003 Admitted Cause And Endogenous Progression
status: draft
owner: runtime-core
source_authority: docs/contracts/runtime-invariants.yml
summary: Defines causal admission rather than wall time or host ticks as the source of VDM world progression.
---

# ADR 0003: Admitted Cause And Endogenous Progression

## Status

Accepted as target architecture. The exact Phase/VDM admission relation remains
open and must be derived before implementation authority is granted.

## Context

VDM requires endogenous model time. Cortex CP12 demonstrates that local retained
state can advance only when explicit work is admitted, while host service and
render cadence remain operational.

Fast execution is not permission to accelerate, regularize, or replace model
time. A commit counter is evidence of accepted transitions, not automatically a
time coordinate.

## Decision

Only a lawful admitted cause may open a VDM entity transition.

Candidate cause classes include:

- afferent receptor events;
- reafferent consequences;
- walker encounters;
- retained unfinished causal work;
- entity lifecycle consequences;
- lawful boundary interactions between active frontiers.

Wall time, host frame count, polling frequency, logging cadence, benchmark step,
or modulo counter SHALL NOT determine Phase or VDM transitions.

## Invariants

- `NO_WORK` changes no authoritative state.
- Disjoint local domains may accumulate different progression depths.
- Wall timestamps remain provenance only.
- Host pacing cannot enter a VDM equation as hidden model time.
- Tick-indexed behavior in the Python reference must be classified before being
  preserved, transformed, or retired.
- No fixed-step comparison tool may become runtime authority.

## Open derivation

The target must define what endogenous coordinate is supplied to each native VDM
law. It may be retained per entity, produced by lawful Phase progression, or
derived from another admitted relation. It cannot be selected for convenience.

## Acceptance gate

The same ordered admitted causes produce the same entity-world state under
different host sleep intervals, logging rates, and service-loop polling rates.

