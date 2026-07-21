# ADR 0026: Iterative executable checkpoints

## Status

Accepted

## Context

The QBL/Xi engine has load-bearing semantic boundaries. A long implementation interval followed by one final integration test would allow primitive-law drift, FFI errors, persistence errors, and performance regressions to accumulate behind incomplete interfaces.

## Decision

Build the engine as a monotonic sequence of executable checkpoints.

Every checkpoint must be:

```text
working
usable
deterministic
tested
explicitly incomplete
```

A later checkpoint extends the previous implementation and reruns every earlier acceptance suite. It may not replace the earlier executable with an unrelated rewrite while keeping the same checkpoint lineage.

## Required checkpoint contents

- executable implementation;
- independent reference behavior;
- golden traces;
- negative controls;
- integration tests;
- failure atomicity tests;
- performance measurements;
- known omissions;
- exact acceptance gate.

## Consequences

The first useful artifact arrives early. Semantic contamination is located at the checkpoint where it enters. Performance changes are measured against a stable baseline. Unfinished structures return explicit statuses or remain absent rather than being filled with placeholders.

The cost is additional packaging and regression work at each stage. That cost is accepted because the primitive kernel and retained-state boundaries are more expensive to repair after downstream coupling.
