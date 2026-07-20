# ADR-0016: Orthad runner execution semantics

**Status:** Accepted  
**Date:** 2026-07-18

## Context

An engine service must be able to advance an Orthad instance, pause it, and run
deterministic validation batches. That operational control cannot become a new
operator selector or allow host cadence to enter the recurrence.

ADR-0006 permits an engine-owned runner to request a tick. This ADR fixes the
execution semantics before Cortex coupling.

## Decision

The runner controls liveness only. It may request that a committed lifted state
advance by one tick or by an exact finite tick count. It may not supply,
influence, predictively substitute, veto, replay, or override `B`, `Q`, or `L`.

Its semantic operations are:

```text
next = tick(current)
result = run_ticks(current, n)  # exactly n repeated tick calls
```

An implementation may pass a reusable workspace, cancellation token checked
between ticks, or output sink for committed receipts. None is an input to
`sigma(Xi_t)` or `F(LiftedState_t, U_t)`. There is no production
`step_with(operator)`, candidate word, operator callback, or API that accepts a
primitive.

For the same valid initial state and tick count `n`, the final state, exact
word, versions, receipts, and fingerprints are independent of:

- wall clock, frame time, render cadence, job cadence, and thread assignment;
- pause and resume points or batch partitioning;
- world causes, gameplay activity, asset completion, query traffic, and cache
  residency;
- receipt consumers, telemetry, and predictions.

Operational pausing changes only how many whole ticks have committed. It occurs
between ticks, never inside the six-component candidate transaction. A
cancelled, failed, or insufficiently provisioned tick consumes no word symbol,
version, or receipt. The runner may provision and retry the unchanged state.

`run_ticks(S, a)` followed by `run_ticks(result, b)` must equal
`run_ticks(S, a + b)` exactly. One writer is serialized per Orthad instance;
readers receive immutable versioned observations of committed states only.

The host may decide whether to start, stop, pause, or request a finite count as
an operational policy. Host facts are never passed into a tick and cannot alter
the operator sequence for any executed prefix. The gameplay scheduler and
Cortex query surface do not own or call the production runner.

## Consequences

- Service scheduling can change latency and executed prefix length, but not
  recurrence semantics.
- Offline tests and deep-oracle runners share the same tick implementation as
  production.
- Primitive receipts remain post-commit facts rather than executable commands.
- Cortex coupling has an explicit negative authority boundary to audit.

## Verification

- For fixed `S` and `n`, varied batch sizes, pauses, clocks, thread placement,
  query loads, cache states, and receipt sinks produce byte-identical canonical
  encodings and fingerprints.
- Batch composition proves `run(a); run(b) == run(a + b)` at canonical and
  randomized boundaries.
- Cancellation and forced allocation failure at every tick boundary leave the
  uncommitted tick entirely absent and retry exactly.
- API and dependency audits reject primitive parameters, candidate words,
  gameplay ownership, query-triggered ticks, and callbacks inside a candidate
  transition.
- A negative control that maps frame cadence or asset completion to operator
  choice fails before integration.
