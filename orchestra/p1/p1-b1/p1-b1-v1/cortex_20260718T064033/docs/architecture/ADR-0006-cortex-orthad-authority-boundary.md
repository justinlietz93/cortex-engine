# ADR-0006: Cortex and Orthad authority boundary

**Status:** Accepted  
**Date:** 2026-07-18

## Context

Cortex needs exact Orthad results, but the custody law forbids an external
primitive dispatcher. Gameplay frames, jobs, and admitted world causes are not
sources of Orthad mathematics.

## Decision

Orthad owns primitive selection and lifted-state mutation. Cortex receives only
immutable, versioned observations and exact query responses from a committed
`LiftedState`.

The production Cortex port:

- accepts no primitive letter or candidate word;
- exposes no component setter;
- does not tick as a side effect of a query;
- returns the observed lifted-state version and fingerprint;
- rejects stale version-bound operations;
- keeps test-only batch runners outside the gameplay API.

An engine-owned Orthad runner may request an atomic `step`, but the request is
not issued by a gameplay scheduler, frame cadence, service cadence, asset
completion, or world reducer. Choosing when an engine instance advances is an
integration policy that must preserve this authority boundary.

## Consequences

- Cortex can consume exact structure without becoming the QBL selector.
- Primitive receipts are diagnostic facts, not commands or gameplay events.
- World transaction throughput cannot silently change the primitive sequence.

## Verification

- Dependency and API audits find no primitive argument on the Cortex side.
- Reordering, delaying, or repeating read queries leaves Orthad unchanged.
- Varying render, job, and world-admission cadence does not change an explicitly
  advanced Orthad trace.
- Negative controls reject direct mutation, query-triggered ticks, and mappings
  from frame count or asset completion to primitive selection.
