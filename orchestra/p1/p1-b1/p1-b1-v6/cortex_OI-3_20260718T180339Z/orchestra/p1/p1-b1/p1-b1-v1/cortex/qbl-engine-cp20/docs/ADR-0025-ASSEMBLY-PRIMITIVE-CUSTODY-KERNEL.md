# ADR 0025: Assembly primitive custody kernel with a zero-dependency Rust control plane

## Status

Accepted for implementation.

## Context

The clean primitive law is retained-state driven. The current state determines one next letter under strict priority `B > Q > L`. It excludes `R/S/T`, fixed windows, clocks, externally supplied words, and projection during custody.

The primitive transition is small, exact, and performance-critical. File handling, memory provisioning, diagnostics, persistence, and game-world orchestration are larger operating-system concerns and do not belong inside the primitive mutation kernel.

## Decision

Implement primitive arithmetic, admissibility, selection, and one-step custody mutation in hand-written x86-64 assembly.

Use Rust as the control plane with the following restrictions:

- `qbl-abi`, primitive wrappers, and reference-law crates are `#![no_std]`;
- production crates use no third-party dependencies unless a later ADR demonstrates a measured need;
- the assembly kernel allocates no memory, performs no system calls, and invokes no external functions;
- Rust owns memory provisioning, persistence, testing, game-world admission, and diagnostics;
- no Rust callback may select `B`, `Q`, or `L` after the full custody kernel is implemented;
- failure is returned as a numeric status and leaves authoritative state unchanged.

## Initial ABI

Checkpoint 0 freezes only the ABI probe and the compact ordered-pair record:

```text
qbl_pair_u64:
    offset 0: u64 u
    offset 8: u64 v
    size:     16
    align:    8
```

The complete custody-state ABI is intentionally deferred until Checkpoint 2 derives and tests every field required by primitive admission.

## Consequences

### Positive

- The primitive hot path has no allocator, runtime, garbage collector, system call, or dependency framework.
- Rust can verify the assembly against a readable reference law.
- The ABI remains narrow enough to audit mechanically.
- Memory-growth policy stays outside primitive selection.

### Negative

- Every supported architecture needs its own kernel implementation.
- Assembly and Rust layouts must be checked continuously.
- Debugging requires differential traces and object-level audits.

## Rejected alternatives

- Implementing primitive selection in Rust and arithmetic in assembly: this would split primitive authority.
- Calling assembly from an ECS or plugin framework: this would place general engine abstractions above the primitive boundary before they are justified.
- Making the whole desktop runtime `no_std`: this would add operating-system plumbing without improving the primitive hot path.
- Reusing the legacy RST assembly kernel: it encodes the revoked fixed-cadence scheduler rather than the clean custody law.

## Verification

Every checkpoint must include:

- assembly/reference differential tests;
- failure atomicity checks;
- ABI layout probes;
- object audit proving no undefined calls or system-entry instructions;
- exact golden traces once complete custody stepping exists.

## CP2 amendment: admission-inspection ABI

CP2 adds a non-mutating inspection ABI containing `u`, `v`, `A`, `k`, and the exact carried quarter-turn count. It derives `j`; callers may not supply an independently mutable global-position field.

This is not yet the final mutating custody-state ABI. History storage and the atomic one-step commit record remain deferred to CP3–CP4 so that their transaction boundary is fixed by working tests rather than guessed in advance.

The assembly inspector now owns the complete primitive admission decision. Rust may request and verify inspection but may not replace its result with a host-selected letter.

## CP3 amendment: assembly owns the complete represented transition

CP3 closes the represented one-step primitive boundary. `qbl_step_u64` receives retained state, derives the primitive internally, performs exactly one `B`, `Q`, or `L`, and emits a transition receipt.

Rust does not inspect and then tell assembly which primitive to execute. CP2 inspection remains a diagnostic and differential surface. The mutating assembly kernel repeats the accepted predicates internally so selection and mutation have one authority boundary.

The kernel has no transition-count input and contains no periodic rule. The canonical 64-prefix is a negative-control test surface, not a runtime window.
