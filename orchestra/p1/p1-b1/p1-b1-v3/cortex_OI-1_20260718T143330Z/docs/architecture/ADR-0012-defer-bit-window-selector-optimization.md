# ADR-0012: Defer bit-window selector optimization

**Status:** Accepted, proposal deferred  
**Date:** 2026-07-18

## Context

Fable proposes using bit length and a top window for most selector comparisons,
with escalation to exact arithmetic. The one-billion-tick observation is
promising but does not cover constructed near-boundary states or all future
depths.

## Decision

OI-1 uses an exact selector reference path. A bit-window fast path is not
authorized in production until a superseding ADR proves that it can never
change primitive selection or retained state. Performance is secondary to
exactness.

## Required evidence

- Differential agreement with exact arithmetic over canonical long runs.
- Constructed and fuzzed states at threshold equality and adjacent values.
- A mandatory exact escalation path with observable counters.
- Demonstrated recovery from stale or corrupt accelerator state.

## Negative controls

- Force every comparison into escalation.
- Corrupt bit length and top-window data independently.
- Exercise exact equality and one-unit-below/above thresholds.
- Fail the test if an approximate result is ever fed back into `LiftedState`.
