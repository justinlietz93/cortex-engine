# Test strategy

## Layer 1: inherited primitive regressions

Every checkpoint reruns CP0 through CP5:

- ABI and assembly object audit;
- balanced refinement exhaustive surface;
- autonomous admission differential surface;
- atomic custody transition surface;
- optional packed-word oracle;
- transient primitive to retained local-Orthad mutation.

## Layer 2: canonical codec agreement

For every prefix from 0 through 80:

1. execute the local-Orthad kernel;
2. measure and encode twice;
3. require deterministic identical bytes;
4. decode into independent destination storage;
5. require exact retained-state equality.

The Rust test suite additionally compares independent Rust bytes against the native C codec for the same prefixes.

## Layer 3: continuation

Create a transition-45 snapshot, destroy the source state, restore into fresh storage, execute 19 additional transitions, and compare with uninterrupted transition 64.

No primitive word is provided to either continuation path.

## Layer 4: negative controls

- every single-byte corruption of the 216-byte fixture;
- every truncation from zero through 215 bytes;
- unsupported version;
- nonzero reserved fields;
- invalid phase, flags, product, pair, chain, or active axis;
- insufficient destination axis capacity;
- overlapping source/destination memory;
- undersized encode buffer;
- target and output sentinels unchanged after failure.

Semantic corruption tests recompute the checksum to prove that structural validation is independent of checksum validation.

## Layer 5: toolchains and runtime instrumentation

- GCC optimized build;
- Clang optimized build;
- GCC AddressSanitizer, UndefinedBehaviorSanitizer, and leak detection;
- Clang UndefinedBehaviorSanitizer;
- GCC static analyzer;
- Cargo workspace tests on the target machine.

The packaging host's Swift-distributed Clang AddressSanitizer runtime faults before CP0 and is therefore not accepted as CP6 evidence. Clang optimized tests and Clang UBSan pass.

## Layer 6: performance

Track separately:

- primitive refinement;
- admission inspection;
- bare custody transition;
- optional packed-word trace;
- local-Orthad mutation;
- 216-byte snapshot encode and decode.

Snapshot encode/decode is persistence-path work, not primitive hot-path work.

## CP8 local-causal coupled transaction

CP8 adds native and Rust tests for:

- repeated no-work calls preserving Phase and world state exactly;
- one admitted cause committing both states once;
- world validation failure discarding the staged Phase mutation;
- Phase axis-capacity failure preventing world commit;
- independent local cells accumulating different commit depths;
- identical world intent meaning under different transient primitive receipts;
- complete nonzero newborn active-axis publication at `L`;
- static rejection of global cadence, persistent word storage, and primitive-to-gameplay branches.

## CP9 hierarchical coordination controls

- no-work pair requests preserve both cells and the coordinator;
- canonical zone ordering makes argument order irrelevant;
- stale versions reject before either local transaction begins;
- one participant fault discards both staged cells;
- participants may autonomously select different primitives;
- unrelated cells remain byte-identical;
- separate coordinators may have equal scoped commit IDs;
- static audit rejects global cadence, primitive queues, and direct QBL calls in
  coordinator code.

## CP10 regional active-frontier controls

- an all-empty participant subset preserves the region and coordinator;
- a four-cell frontier may autonomously select `B`, `Q`, `B`, and `L`;
- participant input order is canonicalized by zone key;
- all expected local versions are checked before staging;
- any participant fault discards the complete staged region;
- disjoint frontiers commute at retained-state level;
- cells outside the active frontier remain byte-identical;
- duplicate participants are rejected before mutation;
- static audit rejects global cadence, primitive queues, direct QBL calls, and
  persistent word state in regional coordinator code.

## CP12 combined local-cell persistence

- compare native encode/decode against the complete wide Phase/world cell;
- continue both uninterrupted and restored cells through the same causes;
- corrupt every byte and truncate at every length;
- reseal semantically invalid data to prove validation is not only checksum-based;
- preserve the destination on every decode failure;
- save one cell while disjoint cells continue;
- compare the Rust encoder to the native transition-500 golden fixture;
- verify atomic file replacement and process-style resume on the target machine.

## CP13 version-tagged presentation effects

- canonicalize effect request batches independent of input order;
- retain exact source-region and source-cell versions;
- deliver effects only when source versions and fingerprints match;
- discard stale effects without mutating authoritative simulation state;
- leave future-version effects pending;
- reject capacity and invalid-record faults atomically;
- audit against global ticks, QBL primitive dispatch, and presentation authority.

## CP14 impure-completion admission controls

- only CP13 stream-request effects can register outstanding completions;
- source versions are inherited from the request rather than trusted from the shell;
- stable asset identity, content version, variant, result, hash, and byte length are retained;
- external arrival order is preserved and reconstructs byte-equivalent retained stream state on replay;
- exact duplicate completions do not advance admission IDs;
- conflicting duplicates, unknown requests, capacity faults, and replay-sequence faults are atomic;
- independent streams may use equal scoped admission IDs;
- static audit rejects machine-local address/handle/timing fields, global cadence, and QBL primitive authority.


## CP18 route-custody controls

- three-slot path with the terminal slot evicted during the first handoff;
- exact terminal-slot restoration before the second handoff;
- continued active progression with both prior slots nonresident;
- stale source-version rejection before pair mutation;
- untouched nonparticipant fingerprint control;
- corrupt retained-slot snapshot rejection with route atomicity;
- transition-155 source provisioning fault, whole-route rollback, and same-cause retry;
- immediate duplicate handoff idempotence;
- byte/state-equal deterministic replay in native and Rust implementations.


## CP19 branching-graph custody controls

- five-node connected branching topology with canonical edge ordering;
- edge declaration permutation and endpoint-orientation invariance;
- explicit `0 -> 2 -> 4` branch traversal while the unused branch is nonresident;
- missing-edge rejection before staging either participant;
- stale source-version rejection before pair mutation;
- untouched nonparticipant Phase/world fingerprints;
- corrupt inactive-node snapshot rejection with whole-graph atomicity;
- transition-155 source provisioning fault, rollback, and same-edge-cause retry;
- immediate duplicate handoff idempotence;
- byte/state-equal native and Rust deterministic replay.

## CP20 multi-traveler occupancy controls

- bootstrap multiple stable travelers, including two travelers in one node;
- submit same-edge requests in reverse input order and require the lower stable traveler key to win;
- verify the losing request does not acquire node or edge custody;
- verify the winning publication mutates only its source and destination cells;
- submit disjoint claims and publish them in opposite orders, then require byte/state equality;
- submit different-edge requests that overlap one node and require deterministic node-conflict loss;
- block unrelated local advancement only on explicitly claimed nodes;
- force a transition-155 provisioning demand and preserve the exact pending claim for retry;
- reject corrupt empty-node snapshots atomically;
- ignore a repeated consumed handoff cause without recreating a claim;
- audit against graph-wide schedulers, global ticks, primitive queues, and claim-time simulation mutation.
