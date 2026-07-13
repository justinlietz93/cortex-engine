# Changelog

## CP11

- Added allocation-free four-limb QBL custody and eight-limb products.
- Added deterministic caller provisioning and exact retry.
- Added wide retained local-Orthad axes and regional rollback tests.
- Added Rust `phase-wide` sources and target-validation CLI.

## CP10

- added Phase Calculus-specific `phase-region` Rust crate and C11 reference;
- generalized pair coordination to a bounded regional participant frontier;
- added duplicate-slot rejection and canonical zone ordering;
- added pre-mutation version validation across every participant;
- added all-or-none publication of the complete staged region;
- proved autonomous `B/Q/B/L` choices inside one four-cell frontier;
- proved disjoint-frontier commutativity and inactive-cell isolation;
- added active-frontier audit, benchmark, CLI, and checkpoint documentation.

## CP9

- added Phase Calculus-specific `phase-causal` Rust crate and C11 reference;
- added canonical two-cell staged commit ordered by zone key;
- added expected-local-version guards and stale-work rejection;
- added all-or-none rollback across participant cells;
- added scoped coordination commit IDs without a global tick;
- proved that participants retain autonomous and potentially different `B/Q/L` selection;
- added participant-order invariance, unrelated-cell isolation, audit, and benchmark;
- documented the accepted and rejected parts of the fractal QBL architecture.

## CP8

- added Phase Calculus-specific local Phase/world cells;
- added one coupled function-level commit boundary;
- added no-work stability and independent local progression;
- added world-fault and Phase-fault rollback controls;
- added fixed inline Phase-axis staging with no hot-path allocation;
- added audit against global cadence, persistent word storage, and primitive-to-gameplay mapping;
- retained the CP7 inert Xi world-intent derivation boundary.

## CP7

- Added zero-dependency `world-core` Rust crate.
- Added one fixed-capacity zone with struct-of-arrays object storage.
- Added stable object keys and generational runtime handles.
- Added fixed 64-byte mutation intents and canonical cause/intent ordering.
- Added lifecycle, exclusive, and additive reducers with full validation before commit.
- Added no-work behavior, explicit spawn-capacity rejection, and diagnostic state fingerprint.
- Added inert Xi/QBL world-admission port with no primitive-kernel dependency.
- Added independent C11 reference, native tests, authority audit, and executed notebook.

## CP6.1

- Fixed Rust semantic equality for `OwnedOrthadState`.
- Unused axis-buffer capacity is no longer treated as authoritative retained state.
- Added compact-versus-overprovisioned snapshot regression coverage.

## CP6

- Added canonical wordless custody-plus-local-Orthad snapshot format.
- Added independent C11 and Rust codecs with byte-exact intended output.
- Added CRC-64/ECMA-182 integrity checking.
- Added transactional decode with destination failure atomicity.
- Added Rust atomic file replacement and parent-directory sync.
- Added snapshot save, inspect, and resume CLI commands.
- Added transition-45 binary, hexadecimal, JSON, and SHA-256 fixtures.
- Added exhaustive single-byte corruption and truncation controls.
- Added snapshot encode/decode benchmark and schema audit.
- ABI version advanced to `0x00010004`.

## CP5

- Added transient primitive mutation of the recovered local Orthad.
- Removed the flat primitive word from authoritative live state.
- Added exact first-axis `i/4895` and wordless continuation controls.
- ABI version advanced to `0x00010003`.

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
