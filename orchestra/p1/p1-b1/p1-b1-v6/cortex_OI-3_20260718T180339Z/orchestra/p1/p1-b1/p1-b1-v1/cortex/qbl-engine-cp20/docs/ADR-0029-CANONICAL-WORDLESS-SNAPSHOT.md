# ADR-0029: Canonical wordless snapshot

## Status

Accepted for CP6.

## Context

CP5 demonstrated that a primitive letter can mutate custody and the recovered local Orthad, be discarded, and leave enough retained state for exact continuation. CP4's packed word remains useful as a test oracle, but it is not production state.

Persistence must therefore serialize the retained mutation rather than reintroduce a permanent primitive log.

## Decision

Create a versioned canonical little-endian snapshot containing custody coordinates and retained local axes only.

Rust owns file orchestration and atomic replacement. A C11 codec provides an independent native implementation and differential surface. Neither implementation stores a primitive word.

Decode is transactional. All bytes and semantic invariants are checked before destination state is committed.

## Consequences

Positive:

- process restart does not require replay;
- the primitive word remains disposable;
- no append-only history log is required in production;
- snapshots are deterministic and cross-language comparable;
- corruption and unsupported versions are rejected before mutation.

Costs:

- snapshot codecs must evolve with the authoritative Orthad representation;
- canonical encoding and checksum add save/load work;
- the current format is fixed to the recovered local kernel and u64/u128 representation.

## Rejected alternatives

### Store the full primitive word and replay

Rejected because it restores a redundant linear history dependency and makes restart cost proportional to prefix length.

### Store only custody coordinates

Rejected because it would discard the retained local Orthad mutation.

### Serialize raw C or Rust memory

Rejected because pointers, padding, endianness, and allocator capacity are not canonical state.

### Add placeholder full lens matrices

Rejected. CP6 predates the completed lifted-object/Orthad recurrence, and placeholder matrices would still be false state. The post-CP20 integration revision must serialize the exact accepted representation.
