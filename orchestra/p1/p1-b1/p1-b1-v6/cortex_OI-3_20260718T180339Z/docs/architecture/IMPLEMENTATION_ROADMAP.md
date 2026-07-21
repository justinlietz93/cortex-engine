# Orthad Integration implementation roadmap

This roadmap operationalizes ADR-0009. ADRs remain authoritative if this file
and an ADR ever differ.

## OI-0: authority migration

- Maintain one active architecture index.
- Preserve old document families under historical canon.
- Copy the accepted handoff and Fable intake into classified research inputs.
- Mark the nested Orchestra project as immutable provenance.

## OI-1: core lifted state

**Status:** complete; M1 passed.

- Create `orthad-core` and the private six-component aggregate.
- Implement `orthad-arithmetic` and the arbitrary-width normalized types in
  ADR-0015 without modifying the CP11 regression substrate.
- Retain the exact ordered word and make `Xi_t` self-emit `U_t`; expose no
  operator argument.
- Compute all six candidates as siblings from one immutable pre-tick state. A
  `B` update uses `q_t`, never `q_(t+1)`.
- Commit all components under one version and the `OrthadCanonicalV1`
  fingerprint from ADR-0014.
- Implement the deterministic runner boundary in ADR-0016, including batching,
  pause, cancellation, and provisioning controls.
- Pass first-step, first-layer, 10,000-tick, and negative-control fixtures.

The independent exact offline oracle and Rust 1.77 target tests pass. The
implementation report at `../OI1_IMPLEMENTATION_REPORT_20260718.md` records
the complete M1 evidence.

## OI-2: exact views

**Status:** accepted; M2 passed.

- Implement point, relation, chart-image, and transfer-image queries.
- Keep explicit reference structures available for differential tests.
- Establish normalized exact value types and stable query receipts.

The read-only typed query module, independent offline model, exhaustive finite
fixtures, negative controls, and Rust 1.77 target validation pass. The
implementation report at `../OI2_IMPLEMENTATION_REPORT_20260718.md` records
the completed evidence.

## OI-3: persistence and residency

**Status:** implemented; M3 Rust 1.77 target confirmation pending.

- Extend CP12 with a versioned full-Orthad block.
- Preserve CP12 backward decode and CP17 independent residency behavior.
- Ship exact baseline persistence before considering deferred tier policy.

`OrthadSnapshotV1`, the append-only CP12 extension boundary, full semantic
restore validation, and independent residency controls are implemented under
ADR-0018. The implementation report at
`../OI3_IMPLEMENTATION_REPORT_20260718.md` records M3 evidence and the remaining
target confirmation.

## OI-4: Cortex port

- Add immutable, versioned exact observations.
- Keep all primitive inputs and component setters out of the interface.
- Prove the gameplay scheduler and Cortex query surface cannot own or call the
  runner and cannot feed host facts into recurrence.
- Port negative controls and retire production proxy surfaces after gates pass.

## OI-5: world admission

- Begin only with a concrete, separately ratified domain mapping.
- Register its exact query declaration, typed intents, versions, and replay
  fixtures.
- Keep the mapping unable to tick or mutate Orthad.

## OI-6: deep validation and release

- Reproduce all accepted one-billion-tick fields and L checkpoints.
- Run the full CP0 through CP20 regression suite.
- Characterize performance without turning observations into silent budgets.
- Publish a deterministic manifest and migration report.
