# ADR-0015: Exact arithmetic backend

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-1 must self-emit primitives and match the exact 10,000-tick oracle without
turning machine width into a mathematical stop or a different operator. It also
must represent exact rational and Gaussian-rational points used by the lifted
hierarchy, charts, and transfers.

CP11 established the correct provisioning semantics but its fixed four-limb
machine profile is not large enough for the OI-1 oracle. Extending that public
struct in place would disturb the frozen CP0 through CP20 substrate and still
tie the recurrence to a compile-time ceiling.

## Decision

Keep the CP11 ABI and implementation unchanged as regression substrate. Reuse
its exact arithmetic, caller-provisioning, retry, and no-false-fallback
semantics in a new private `orthad-arithmetic` crate owned by `orthad-core`.
Do not expose CP11's fixed arrays as the retained OI-1 representation.

The crate is in-repository, has no third-party arithmetic dependency, and
supports `no_std` with `alloc`. It provides fallible operations over these
canonical logical types:

- `BigNat`: little-endian base-`2^64` limbs, no high zero limbs; zero is an
  empty limb vector;
- `BigInt`: sign in negative, zero, or positive form plus `BigNat` magnitude;
  zero has zero sign and empty magnitude;
- `GaussianRational`: `(a + b*i) / d`, where `a` and `b` are `BigInt`, `d` is a
  positive `BigNat`, and `gcd(abs(a), abs(b), d) = 1`;
- ordinary exact rationals: the same type with `b = 0`.

All constructors normalize signs and common factors. Zero has denominator one.
Noncanonical internal values cannot enter `LiftedState`.

Primitive custody uses positive `BigNat` values for `u` and `v`. Products,
sums, selector comparisons, exact division checks, refinement factors, point
operations, and Gaussian multiplication are arbitrary width. Natural retained
counters, including `A`, `k`, `j`, and carried quarter turns, also use
arbitrary-width values so representation exhaustion never changes the
recurrence.

### Allocation and provisioning

`orthad-core` owns a reusable, non-authoritative `TickWorkspace`. The workspace
contains scratch limbs and candidate buffers but is not part of the lifted
state, fingerprint, snapshot, selector, or recurrence.

Every growth operation is fallible. The implementation uses checked size
arithmetic and fallible reservation before writing authoritative state. A
provisioning or allocation failure returns a typed demand or error and leaves
the current lifted state, exact word, version, fingerprint, and receipt
unchanged. Retrying with more workspace starts from the same state and must
self-emit the same operator.

No arithmetic error may be reinterpreted as `B` being unavailable, `Q` or `L`
becoming admissible, saturation, truncation, approximation, or halt. The u64
and CP11 paths may be used only as proven fast paths whose result is identical
to the arbitrary-width path.

Candidate values are constructed outside authoritative state. Publication
moves a fully normalized and validated candidate into place only after the
ADR-0003 transaction succeeds.

### FFI ownership

Rust owns opaque lifted-state and workspace handles. A C boundary may borrow
validated input or receive copied canonical output, but it cannot own a Rust
`Vec`, retain an interior pointer, mutate limb capacity, or supply an operator.
Creation, cloning, querying, ticking, and destruction have explicit ownership
functions. Failed FFI calls publish no output handle and consume no input
handle.

Snapshot and fingerprint encodings use the storage-independent canonical
number encodings in ADR-0014, never native limbs, vector capacity, or allocator
layout.

### Differential validation

The accepted Python reference is the independent oracle. Differential tests
cover each arithmetic operation, normalization, primitive self-emission, full
ticks, and exact queries. The first-step and first-layer fixtures run before the
10,000-tick oracle. Randomized and adversarial values cover carry chains,
unequal limb lengths, common factors, signed Gaussian numerators, zero, and
allocation failure.

## Consequences

- OI-1 has no fixed mathematical limb ceiling.
- CP11 remains executable and byte-stable while its transaction semantics are
  carried forward.
- Workspace capacity is operational state only and cannot cause divergent
  primitive selection.
- Exact arithmetic is available to OI-2 views without introducing a second
  numeric authority.

## Verification

- Differential property tests compare `BigNat`, `BigInt`, rational, and
  Gaussian-rational results with Python integers and exact rationals.
- The exact 10,000-tick primitive word, custody values, counts, and checkpoint
  fields match the accepted oracle.
- u64 and CP11 fast paths agree with the arbitrary-width path at every shared
  input boundary.
- Forced reserve failure at each growth site leaves state and outputs
  unchanged; retry produces the same primitive and next fingerprint.
- Canonically equal values with different former capacities serialize and
  fingerprint identically.
- FFI ownership, aliasing, double-destroy, partial-output, and unwind controls
  fail closed.
