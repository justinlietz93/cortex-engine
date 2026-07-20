# OI-1 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-1  
**Implementation status:** Candidate complete; Rust target validation pending

## Outcome

The OI-1 implementation now exists in the sibling `orthad-engine/` workspace.
The accepted CP0 through CP20 package and all v1.3 and v19 through v22 research
inputs remain unchanged.

The new core owns the full retained object:

```text
(Xi, P, OmegaPlus, OmegaMinus, TransferPlusToMinus, TransferMinusToPlus)
```

Its only public transition is `LiftedState::tick(&self, workspace)`. There is no
operator argument. `Xi_t` self-emits one primitive under the accepted
recurrence. The six candidate components are constructed from one immutable
pre-tick state and publish together only after full validation and canonical
fingerprinting.

For `B`, the structural factor is computed from the pre-tick pair:

```text
f_B = u_t / (u_t + v_t)
```

Custody advances to `(v_t, u_t + v_t)` inside the same candidate. No component
reads post-tick custody while deriving that tick's structure.

## Implemented surfaces

- `orthad-arithmetic`: in-repository arbitrary-width `BigNat`, `BigInt`, exact
  rational, and Gaussian-rational operations with canonical normalization and
  fallible growth.
- `orthad-core`: exact packed word custody, primitive self-emission, ordered
  completed hierarchy and active layer, opposed chart descriptors, typed
  transfers, immutable atomic tick, receipts, provisioning and retry, and a
  deterministic finite-count runner.
- `OrthadCanonicalV1`: normalized logical serialization and SHA-256 fingerprint
  independent of native limbs, capacity, allocation slack, caches, and
  materialization.
- Failure controls: insufficient provisioning and injected failure after every
  candidate stage leave the input state, word, version, and fingerprint
  unchanged.

The workspace contains no third-party Rust dependencies. CP11 remains intact;
OI-1 carries its exact retry semantics into the new dynamic workspace rather
than changing the fixed CP11 ABI.

The independent Python oracle is retained at
`verification/oi1_reference.py`, outside `orthad-engine/`. It is
repository-level validation only. Python is not an engine dependency, build
input, linked component, or runtime surface, and no Python file is present
inside the Rust workspace.

## Accepted baseline bindings

| Baseline | SHA-256 |
|---|---|
| Orthad v1.3 rule lock | `23106f22fe176d8d976e37edba209b8f618a0498af5a03e7f4fc5a08d7e86eea` |
| v19 first `B` package | `4037c8e961631ca4941401438f55d643f30976710d548d41db8e2b86a27b4b4a` |
| corrected v20 first `Q` package | `73fc706f20a5c4a189f7c3ac0b72ef131a8a6f4d72a7c42544096928a6ad30bc` |
| v21 first `L` package | `f8724e35e531e70f5ea1b178a21ca4850819135dbe5bbcd3952fd86a05bf51ae` |
| v22 deep-execution package | `c3f5b81e93cc63766ce720f48b7e7e72cf3074cfbdcac5d07b25d17db740ef6a` |
| expanded implementation-handoff inventory | `3c8a3d21a917e585ca81b50bed6850e4e9942123ec95e1a9c641f2b6e1b93c90` |
| CP0 through CP20 package inventory | `469c6dfe111c6628117fe79b098d5892496635bbc03579acf0bf69b3d09d8771` |

## Validation evidence

The independent exact Python/Fraction reference check passes 12 of 12 controls:

- initial canonical fingerprint;
- pre-tick first `B` factor;
- first `Q`;
- first `L`;
- post-`L B` and post-`L Q`;
- first three `L` ticks at 15, 45, and 103;
- exact layer sizes through the third `L`;
- accepted 10,000-tick primitive word SHA-256;
- final arbitrary-width pair hashes;
- final custody coordinates and primitive counts.

The 10,000-tick result is:

```text
B = 5903
Q = 4088
L = 9
A = 9
k = 1031
j = 4098
quarter_turns = 4088
word_sha256 = 4c2b050028237179f126f2e03504e7a3384daa7d9343bd81a80732a504cd132e
```

All Rust source files parse successfully with the Rust grammar. The native
CP0 through CP20 `make check` suite remains the regression gate.

This environment does not contain `cargo`, `rustc`, or `rustup`, so the new
Rust workspace has not yet received target compilation, unit tests, doctests,
Clippy, or sanitizer-backed FFI validation here. OI-1 acceptance therefore
requires the supplied Rust commands to pass on a machine with Rust 1.77:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The implementation does not claim the OI-1 exit gate until those target tests
pass. The mathematics and accepted recurrence are complete; the remaining
status is implementation validation only.
