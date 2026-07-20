# Changelog

## CP20

- added up to four stable traveler identities in one retained branching graph;
- added explicit node occupancy masks plus node and edge claim ownership;
- canonicalized admitted claim sets by edge key, traveler key, then request key;
- added deterministic same-edge and overlapping-node conflict resolution;
- kept claim admission observational with no Phase/world mutation authority;
- added pair-local all-or-none publication for every granted handoff;
- preserved disjoint-claim commutativity without a graph-wide scheduler;
- preserved pending claims across provisioning failure for exact retry;
- retained empty-node wordless eviction, corruption rejection, duplicate idempotence, and replay;
- added native/Rust implementations, CLI, audit, benchmark, ADR, documentation, and target validation;
- marked CP20 as the current roadmap review boundary.

## CP19

- generalized retained linear routes into bounded connected adjacency graphs;
- canonicalized undirected edge pairs independent of declaration order and orientation;
- assigned stable graph-scoped edge keys after canonical sorting;
- added explicit branch admission without graph-selected QBL primitives;
- retained pair-local all-or-none source/destination publication;
- added missing-edge and stale guards, nonparticipant isolation, independent branch eviction, corruption rejection, provisioning retry, duplicate idempotence, and replay;
- added native/Rust implementations, CLI, audit, benchmark, documentation, and target validation.


## CP18

- added bounded retained routes of two to four independent Phase/world cells;
- added exact eviction and restoration for empty nonactive route members;
- added adjacent pair handoff guarded by both local commit IDs;
- preserved autonomous QBL selection for each handoff participant;
- preserved stable traveler identity and health across zone-local object-key replacement;
- added stale rejection, nonparticipant isolation, provisioning rollback, retry, duplicate idempotence, and deterministic replay;
- added native/Rust implementations, CLI, audit, benchmark, documentation, and target validation.


## CP17.1

- added the missing test-only `phase-completions` path dependency to `phase-return`;
- restored successful Rust workspace compilation for the CP17 test module;
- changed no runtime dependency, ABI, persistence format, native implementation, or CP17 behavior.

## CP17

- added exact empty-origin snapshot and resident-memory eviction after a completed cross-zone traversal;
- allowed the active destination to continue local causes while the origin is nonresident;
- restored the origin only after checksum, zone, local-version, Phase-fingerprint, and world-fingerprint validation;
- kept snapshot restoration observational with no direct simulation mutation authority;
- added an explicit atomic return cause with independent local QBL selection for both participants;
- preserved traveler health and stable identity across the round trip;
- added provisioning rollback, same-return-cause retry, duplicate idempotence, deterministic replay, CLI, audit, and benchmark surfaces.

## CP16

- added a two-zone streamed traversal transaction in native C and no_std Rust;
- allowed the source cell to continue local work while destination streaming is pending;
- bound completion freshness to the destination source version rather than a global barrier;
- staged source actor despawn and destination actor spawn as one all-or-none publication;
- retained a stable traveler identity across zone-local object-key replacement;
- preserved independent local QBL selection for source and destination participants;
- added stale-destination rejection, provisioning rollback and same-completion retry;
- added duplicate idempotence, deterministic replay, CLI, audit, benchmark, and target validation.

## CP15

- added a narrow playable streamed-zone data slice in native C and no_std Rust;
- connected wide local Phase/world transactions to version-tagged stream effects and deterministic completion admission;
- completion admission remains observational and cannot mutate simulation;
- activation requires a separate explicit gameplay cause and exact source-version equality;
- stale completion rejects before mutation;
- activation world faults roll back the staged Phase transition and preserve retry;
- duplicate activation is idempotent;
- added CP15 native tests, Rust tests, CLI, audit, benchmark, and target validation script.

## CP14

- Added bounded deterministic admission of impure-shell asset completions.
- Bound completions to registered CP13 stream-request effect identities.
- Inherited source-region and source-cell versions from the request record.
- Added exact arrival-order replay with stream-scoped admission IDs.
- Added duplicate idempotence and atomic mismatch/capacity rejection.
- Prohibited raw pointers, OS handles, completion timestamps, global ticks, and simulation mutation authority.
- Added native/Rust implementations, CLI, audits, tests, and benchmark.

## CP13

- Added immutable render, audio, and streaming effect records.
- Added scoped source-region and source-cell version tags.
- Added stale-result discard and future-version deferral without simulation authority.
- Added canonical batch ordering and fixed-capacity failure atomicity.
- Added zero-dependency Rust and independent C11 implementations.
- Removed CP12 Rust unused-import warnings.


## CP12

- Added one versioned snapshot for a complete wide Phase/world cell.
- Added native and Rust codecs with a shared 1,552-byte transition-500 fixture.
- Added atomic Rust file replacement and process-style resume.
- Added corruption, truncation, semantic-validation, and failure-atomicity tests.
- Added independent cell streaming without regional or world-wide save barriers.
- Rebuilt provisioning slack, spare axes, and lookup buckets instead of persisting them as history.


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
