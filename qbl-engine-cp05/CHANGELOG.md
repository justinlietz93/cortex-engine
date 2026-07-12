# Changelog

## CP4

- Added `qbl_retained_state_u64` with caller-owned packed word storage.
- Added assembly `qbl_step_record_u64`.
- Added exact two-bit encoding: unused/B/Q/L = `00/01/10/11`.
- Added explicit `WORD_FULL` and `INVALID_WORD` statuses.
- Added target-slot integrity checking and function-level failure atomicity.
- Added C and Rust reference implementations.
- Added native and Rust `record-trace` CLI surfaces.
- Added exact first-domain and 64-prefix packed fixtures.
- Added replay and tamper-detection controls.
- Added recorded-step benchmark.
- ABI version advanced to `0x00010002`.

## CP3

- Added atomic assembly-owned primitive transition.
- Locked the no-fixed-cadence control.

## CP2

- Added non-mutating primitive admission inspection.

## CP1

- Added exact balanced-refinement assembly kernel.

## CP0

- Added native ABI and assembly linkage proof.

## CP5

- Reclassified CP4 packed word as an optional verification oracle rather than production-authoritative state.
- Added `qbl_step_orthad_local_u64` in x86-64 assembly.
- Added exact local-axis representation `i^phase * origin_product/current_product`.
- Added same-call B/Q/L mutation, L latch/extend, and disposable primitive receipts.
- Added trace-independence, wordless snapshot continuation, atomic-failure, differential, CLI, notebook, and benchmark surfaces.
- Preserved the hard boundary around the unresolved full dual-chart Orthad recurrence.
