# ADR 0001: Rust Native Substrate with Narrow C and Assembly Kernels

## Status
Proposed

## Context

The product needs a maintainable native runtime with explicit memory control, deterministic orchestration, portable persistence, and the ability to integrate specialized low-level kernels.

The supplied sources already demonstrate three language roles:

- Rust hosts the native connectome and exports a C ABI.
- x86-64 assembly implements the Xi state transition.
- C provides the Xi harness and an MPFR-based analytic service.

The original direction toward Rust is sound, but the language boundary must be more precise. Treating all performance-critical code as presumptively assembly would increase ABI, portability, and verification costs before profiling identifies a need.

## Decision

Use Rust as the owning implementation language for the production runtime, world state, tick orchestration, persistence, validation, metrics, and safe subsystem APIs.

Use C or assembly only behind narrow, versioned interfaces when one of these conditions is met:

1. an existing validated kernel must be reused;
2. a measured hot path cannot meet its budget in clear Rust;
3. an external native library is required;
4. instruction-level behavior is itself part of the kernel contract.

Python remains a prototype, fixture-generation, and analysis language. Python is not part of the authoritative production tick.

## Invariants

- Rust owns allocation, lifetime, error propagation, and subsystem shutdown.
- Unsafe code is isolated in `*_sys` crates or tightly scoped modules.
- Native kernels never receive unrestricted pointers into complex Rust-owned graphs.
- Every FFI record has an explicit layout, size, alignment, ownership, and version contract.
- A pure or safe Rust reference path exists for any kernel whose result is authoritative, unless the assembly behavior itself is the accepted specification.
- Optimization begins from profiles, not language preference.

## Detailed design

The workspace separates raw bindings from safe wrappers:

- `xi_sys`: symbol declaration, build integration, and `repr(C)` record.
- `xi_kernel`: initialization, semantic accessors, trace tests, and error handling.
- `phase_packet_sys`: optional MPFR binding, disabled from the core tick by default.
- `connectome_core`: Rust-native API.
- `connectome_ffi`: optional external C ABI wrapper.

Native build artifacts are reproducibly generated from source. Prebuilt `.so` and `.rlib` files are not treated as source-of-truth deliverables.

## Consequences

### Benefits

- The architecture has one primary ownership and error model.
- FFI risk remains bounded and auditable.
- Most code remains portable across x86-64 and future targets.
- Assembly optimization can be retained where it carries semantic or measured value.

### Costs and risks

- Build tooling must support mixed Rust, C, and assembly sources.
- ABI tests become mandatory.
- Some existing C-facing APIs will need Rust-native equivalents.
- A safe wrapper can add design work even when runtime overhead is negligible.

## Alternatives considered

### C++ as the primary runtime

Rejected because the current code and intended safety model already align better with Rust ownership and explicit unsafe boundaries.

### C as the primary runtime

Rejected because the world engine needs many long-lived stateful subsystems, schema evolution, and concurrency checks that benefit from Rust's type system.

### Assembly-first implementation

Rejected because most engine costs are expected to come from data movement, storage design, and algorithmic work rather than instruction selection. Assembly remains available for proven kernels.

### Python production runtime

Rejected for the authoritative engine because interpreter overhead and object layout make tight memory and latency contracts harder to enforce.

## Verification gate

- Mixed-language workspace builds from a clean checkout.
- All unsafe modules are listed and reviewed.
- Xi ABI layout tests pass in C and Rust.
- No checked-in prebuilt library is required for a release build.
- Release panic behavior and FFI error translation are tested.

## Revisit triggers

- Rust tooling cannot target required hardware or operating systems.
- A major subsystem requires a foreign runtime whose ownership model dominates the process.
- Measured FFI overhead becomes material at the selected call granularity.
