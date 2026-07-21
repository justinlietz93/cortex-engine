# ADR 0014: Verification, Observability, and Benchmark Evidence

## Status
Proposed

## Context

The original documents contain ambitious performance and determinism claims, but the supplied package does not include the benchmark artifacts needed to verify most of them. Planning requires the claims to remain visible without promoting estimates into facts.

The revised architecture also makes a specific performance claim that must be tested: Xi should improve the engine primarily by suppressing semantically inactive work, not by saving a few instructions inside `xi_step`.

## Decision

Every architectural performance or correctness claim must be attached to an executable fixture and a machine-readable evidence record.

The engine emits structured metrics and deterministic traces without making telemetry authoritative.

## Invariants

- A benchmark names its exact workload.
- Results include machine, compiler, build flags, and source identity.
- Latency-sensitive results report distributions, not only a best time.
- Correctness fixtures run before performance comparisons.
- Trace output cannot change authoritative results.
- Estimates are labeled as estimates until measured.
- Xi benchmarks distinguish kernel cost from work avoided by phase routing.
- Optimized implementations retain a reference semantic trace.

## Detailed design

Required test classes:

1. **Unit contracts**
   - numeric overflow and rounding;
   - handle validation;
   - Xi field transitions and semantic edge events;
   - serialization encoding;
   - generation-receipt completeness.
2. **Golden traces**
   - Xi 192-step trace and longer articulation trace;
   - Xi lane-activation trace;
   - minimal world scenario;
   - connectome observation/influence fixture.
3. **Replay tests**
   - repeated process run;
   - checkpoint split;
   - generated-base reconstruction plus overlay;
   - zone load-order permutation;
   - thread-count matrix.
4. **Fault tests**
   - corrupt checkpoint;
   - truncated journal;
   - capacity exhaustion;
   - lane budget exhaustion;
   - invalid FFI pointers in a dedicated native harness;
   - NaN or non-finite connectome output.
5. **Performance tests**
   - world-only baseline;
   - raw Xi kernel overhead;
   - Xi-routed versus always-on subsystem execution;
   - per-lane duty cycle and work suppression;
   - connectome reference and packed modes;
   - persistence write, direct packed load, and regeneration;
   - multi-zone boundary exchange.

Required comparative measurements include:

```text
always-on subsystem work
versus
Xi-routed subsystem work
```

with equal accepted semantics for the fixture where equivalence is expected. When phase routing intentionally changes semantics, the benchmark must state that it is comparing two different accepted models rather than claiming a pure optimization.

The evidence directory for a run contains JSON metadata, CSV or binary raw samples, state hashes, lane traces, and a concise Markdown summary.

## Consequences

### Benefits

- Design claims remain trustworthy.
- Regressions are visible at the subsystem boundary that caused them.
- Xi's actual value can be measured as reduced active work and coherent generative structure.
- Optimization can target measured costs.
- External review can reproduce results.

### Costs and risks

- Benchmark fixtures and evidence schemas require maintenance.
- Instrumentation may affect timings and therefore needs controlled modes.
- Target-machine runs take time and cannot all execute in ordinary CI.
- Semantic and pure-performance comparisons must not be mixed.

## Alternatives considered

### Informal timing from development runs

Rejected as the basis for architecture guarantees because workload and environment are not controlled.

### Benchmark only `xi_step`

Rejected because Xi's intended performance contribution is work selection, not merely transition speed.

### Microbenchmarks only

Rejected because cache, persistence, phase routing, and subsystem interaction costs appear only in integrated fixtures.

### End-to-end benchmark only

Rejected because regressions would be difficult to localize.

## Verification gate

- Evidence schema is checked into the repository.
- Xi golden trace and lane trace run in CI.
- World replay fixture runs in CI.
- Connectome packed-state equivalence fixture runs before optimized benchmarks are accepted.
- Regeneration plus overlay fixture reproduces the materialized zone hash.
- Target-machine benchmark bundle is generated for each milestone.
- Documentation links each accepted performance claim to an evidence file.

## Revisit triggers

- The project adopts an external benchmark framework that satisfies all required metadata and raw-data needs.
- Instrumentation overhead prevents meaningful measurement and requires lower-level sampling.
