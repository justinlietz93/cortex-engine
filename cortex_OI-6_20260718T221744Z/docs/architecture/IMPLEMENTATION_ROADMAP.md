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

**Status:** accepted; M3 passed.

- Extend CP12 with a versioned full-Orthad block.
- Preserve CP12 backward decode and CP17 independent residency behavior.
- Ship exact baseline persistence before considering deferred tier policy.

`OrthadSnapshotV1`, the append-only CP12 extension boundary, full semantic
restore validation, and independent residency controls are implemented under
ADR-0018. The implementation report at
`../OI3_IMPLEMENTATION_REPORT_20260718.md` records the completed M3 evidence.

## OI-4: Cortex port

**Status:** accepted; M4 and M6 controls passed.

- Add immutable, versioned exact observations.
- Keep all primitive inputs and component setters out of the interface.
- Prove the gameplay scheduler and Cortex query surface cannot own or call the
  runner and cannot feed host facts into recurrence.
- Port negative controls and retire production proxy surfaces after gates pass.

ADR-0019 implements an execution-free `orthad-read-contract` capability and a
`cortex-port` crate whose production dependency graph cannot reach
`orthad-core`. All thirteen exact OI-2 queries cross the port under one captured
version and fingerprint. The frozen CP `InertXiPort` remains only regression
evidence, not an active integration surface. The implementation report at
`../OI4_IMPLEMENTATION_REPORT_20260718.md` records the accepted OI-4 controls
and Rust 1.77 target evidence.

## OI-5: world admission

**Status:** admission mechanism and Rust 1.77 target confirmation accepted;
production registry empty; M5 policy gate not claimed.

- Retain an empty production registry until a concrete domain mapping is
  separately ratified.
- Validate stable policy identity and version, a policy-specific exact query
  declaration, external cause, exact Orthad binding, canonical participant
  versions, capacities, and invariants.
- Stage and validate the complete world candidate before infallible atomic
  publication.
- Keep every mapping unable to query dynamically, tick or mutate Orthad, read
  primitive letters, or consume host time and scheduler order.

ADR-0020 implements the lawful transaction mechanism without promoting a
synthetic test policy into production authority. The implementation report at
`../OI5_IMPLEMENTATION_REPORT_20260718.md` records the controls and explicitly
leaves the separately ratified first-policy M5 gate open.

## OI-6: deep validation and release

**Status:** engine Rust target, characterization, and M7 exact outputs passed.
An inert standalone compiler warning was corrected and promoted to an error;
the corrected container requires a final warning-free deep-script rerun.

- Reproduce all accepted one-billion-tick fields and L checkpoints.
- Run the full CP0 through CP20 regression suite.
- Characterize performance without turning observations into silent budgets.
- Publish a deterministic manifest and migration report.

ADR-0021 implements independent Rust and accepted-C billion-tick reproduction,
keeps the compact validator outside the engine, and adds a full
`LiftedState::tick` characterization example. The implementation, deep-oracle,
and performance reports record the release evidence and scope boundary. No
later OI checkpoint is authorized by this roadmap.
