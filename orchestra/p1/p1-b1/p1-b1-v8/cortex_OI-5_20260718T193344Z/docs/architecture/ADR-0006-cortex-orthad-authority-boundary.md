# ADR-0006: Cortex and Orthad authority boundary

**Status:** Accepted  
**Date:** 2026-07-18

## Context

Cortex needs exact Orthad results, but the custody law forbids an external
primitive dispatcher. Gameplay frames, jobs, and admitted world causes are not
sources of Orthad mathematics.

## Decision

`Xi_t` owns primitive self-emission and Orthad owns lifted-state mutation.
Cortex receives only immutable, versioned observations and exact query
responses from a committed `LiftedState`.

The production Cortex port:

- accepts no primitive letter or candidate word;
- exposes no component setter;
- does not tick as a side effect of a query;
- returns the observed lifted-state version and fingerprint;
- rejects stale version-bound operations;
- keeps test-only batch runners outside the gameplay API.

An engine-owned Orthad runner may request an atomic `tick` or an exact finite
tick count. It requests advancement only; it does not provide an operator or
any fact used by the recurrence. ADR-0016 fixes pause, batching, failure, and
host-cadence semantics. The gameplay scheduler, Cortex query surface, frame
cadence, service cadence, asset completion, and world reducer do not own or
call the runner.

## Consequences

- Cortex can consume exact structure without becoming the QBL selector.
- Primitive receipts are diagnostic facts, not commands or gameplay events.
- World transaction throughput cannot silently change the primitive sequence.

## Verification

- Dependency and API audits find no primitive argument on the Cortex side.
- Reordering, delaying, or repeating read queries leaves Orthad unchanged.
- Varying render, job, and world-admission cadence does not change an explicitly
  advanced Orthad trace.
- Runner batching and pause points satisfy the exact composition controls in
  ADR-0016.
- Negative controls reject direct mutation, query-triggered ticks, and mappings
  from frame count or asset completion to primitive selection.
