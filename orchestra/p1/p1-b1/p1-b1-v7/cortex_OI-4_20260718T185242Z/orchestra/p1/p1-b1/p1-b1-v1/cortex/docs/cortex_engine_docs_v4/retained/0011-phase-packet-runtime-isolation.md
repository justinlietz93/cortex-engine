# ADR 0011: Isolate the MPFR Phase Packet from the Real-Time Tick

## Status
Proposed

## Context

The supplied `native_phase_packet_v8.c` computes pi with MPFR using a Gauss-Legendre AGM iteration, decimal extraction, carry probing, certification logic, and benchmarks. It uses a global mutable cache and dynamic allocation in benchmark functions.

This code may be valuable for analytic, certification, or content-generation tasks, but it does not share the real-time memory and determinism profile of Xi or the intended integer world state.

## Decision

Treat the phase-packet library as optional analytic tooling outside the authoritative real-time tick.

Permitted roles include:

- offline content generation;
- build-time table generation;
- verification or certification tools;
- developer experiments;
- non-causal telemetry analysis.

Any future proposal to place it in the causal tick requires a new ADR covering thread safety, latency, persistence, numeric determinism, and failure handling.

## Invariants

- The core engine builds and runs without MPFR/GMP.
- No authoritative tick waits on phase-packet output.
- Analytic results that become game content are materialized into versioned data with provenance.
- Global cache state is not shared concurrently.
- Tool failure cannot mutate or corrupt a live world.

## Detailed design

The workspace feature `phase-packet-tools` may enable the binding crate and CLIs. Generated artifacts include:

- algorithm and tool version;
- input parameters;
- output hash;
- precision and rounding mode;
- certification fields;
- generation timestamp as metadata only, not causal simulation input.

## Consequences

### Benefits

- The core runtime avoids a heavy optional dependency.
- Real-time latency is not exposed to arbitrary-precision work.
- The analytic tool can evolve independently.
- Numeric roles remain honest and distinct.

### Costs and risks

- Generated analytic content needs a build or import pipeline.
- Tooling and runtime may use different numeric representations.
- Reusing results requires provenance and schema management.

## Alternatives considered

### Run MPFR calculations inside every tick

Rejected because no world requirement or benchmark currently justifies it.

### Remove the phase-packet code

Rejected because it may remain useful as a separate validated analytic service.

### Convert all MPFR outputs to `f64` and treat them as ordinary runtime constants

Rejected unless conversion, precision, and provenance are explicit.

## Verification gate

- Default engine build has no MPFR/GMP dependency.
- Tool feature builds in an environment with the required libraries.
- Generated artifact format includes provenance and hash.
- Concurrent calls are prevented or a per-instance context replaces the global cache.

## Revisit triggers

- A concrete causal mechanic requires arbitrary-precision computation at runtime.
- A bounded precomputed representation cannot satisfy that mechanic.
