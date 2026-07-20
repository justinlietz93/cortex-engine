# ADR 0004: Tiered Determinism, Phase Semantics, and Numeric Contract

## Status
Proposed

## Context

"Deterministic" can mean several different things:

- repeated execution of the same binary on one machine;
- identical results across supported machines with the same target features;
- identical durable state across compiler versions and architectures;
- merely similar behavior within numeric tolerances.

The Xi kernel uses explicit 64-bit integer instructions and can support a strong bitwise contract once overflow, signed interpretation, ABI layout, and semantic event derivation are frozen. The native connectome uses `f64`, transcendental functions, and compiler-optimized arithmetic, so cross-platform bitwise identity is not currently established.

Xi phase routing, generation keys, and mutation overlays also become part of determinism. Two builds that agree on `xi_step` but disagree on route-table interpretation or spatial expression do not define the same world.

## Decision

Adopt explicit determinism tiers.

### Tier D0: Observational repeatability

Used only for exploratory tools. Results may vary within declared tolerances.

### Tier D1: Same-build replay

The same release binary, target features, configuration, checkpoint, journal, Xi semantic version, and route table must produce identical authoritative hashes.

### Tier D2: Supported-platform replay

All approved builds for one platform contract must produce identical authoritative hashes.

### Tier D3: Canonical cross-platform replay

The durable specification defines exact arithmetic, ordering, overflow, rounding, serialization, Xi event derivation, route-table semantics, and generation-key mixing independent of compiler and CPU.

The initial world core, Xi integration, phase routing, generation receipts, and mutation overlays target D3. The current connectome integration initially targets D1 unless and until either:

1. a fixed-point or software-defined numeric implementation is accepted;
2. a bounded supported-platform floating-point contract reaches D2; or
3. connectome influence decisions are journaled rather than recomputed during canonical replay.

## Invariants

- Every authoritative numeric type declares width, scale, rounding, saturation or wrap behavior, and invalid-value handling.
- Xi semantic edge events are exact functions of consecutive accepted Xi states.
- Route-table order and overflow behavior are versioned.
- Generation keys specify every integer mixing step and domain tag.
- Hash-map or set iteration order never affects authoritative results unless the container has a canonical order.
- Floating-point values that affect future authoritative state are covered by the declared determinism tier.
- Serialization uses fixed endianness and canonical record order.
- Any auxiliary pseudorandom stream uses named deterministic state with persisted initialization and draw position.
- Wall-clock time never enters the simulation except as a journaled input.

## Detailed design

Authoritative fixed-point types are newtypes, not naked integers. ADR 0019 and `spec/WORLD_SCHEMA_V0.md` close the v0 choices as `LocalPosQ16_16(i32)`, `VelocityQ16_16(i32)`, `NormQ0_16(u16)`, and `SignedQ8_8(i16)`.

Each type has checked conversion and explicit arithmetic helpers. Release builds do not silently change overflow behavior from debug builds.

Xi arithmetic is documented as modulo `2^64` where applicable. Signed interpretation of interval numerators is explicit because the C runner stores negative seed values in `uint64_t` fields and later prints them through signed casts.

A `XiPhaseAddress` is serialized semantically. It must not depend on raw struct padding or an implementation-specific hash.

A generation mixer uses specified integer operations, constants, domain separation, width, and wrap behavior. Replacing it requires a generator-version change.

The connectome packed-state milestone preserves the reference numeric order where possible. Numeric-width or approximation changes are separate decisions and equivalence tests.

## Consequences

### Benefits

- Determinism claims become testable and scoped.
- Xi phase, route, and generation semantics remain stable across implementations.
- The engine can use `f64` where appropriate without falsely describing all results as portable bitwise truth.
- Replay and network design have a clear foundation.

### Costs and risks

- Fixed-point design requires range analysis.
- D3 arithmetic may be slower or more complex than native floating point.
- Versioned generation and route semantics create migration obligations.
- Journaling connectome decisions can increase replay data size if stronger numeric determinism is deferred.

## Alternatives considered

### Declare all IEEE-754 behavior deterministic

Rejected because compiler flags, fused operations, libm implementations, and target features can alter bit patterns.

### Ban all floating point immediately

Rejected because it would force a premature rewrite of the working connectome before a reference replay harness exists.

### Treat route tables and generation mixers as non-semantic implementation details

Rejected because they change which work occurs and what content is generated.

### Tolerance-based replay for authoritative world state

Rejected because divergent state can compound over long simulations and make exact persistence debugging impossible.

## Verification gate

- Numeric type document lists range and overflow behavior.
- D1 replay suite passes for the complete integrated engine.
- Xi wrap, carry, edge-event, and signed interval fixtures pass.
- Route-table and generation-mixer golden vectors pass.
- Floating-point causal paths are enumerated.
- The accepted connectome replay strategy is implemented and tested.

## Revisit triggers

- Multiplayer requires a stronger tier sooner than planned.
- The connectome becomes non-causal or purely advisory, reducing its determinism burden.
- Fixed-point range or performance proves unsuitable for a specific world field.
- Xi arithmetic width or semantic formulation changes.
