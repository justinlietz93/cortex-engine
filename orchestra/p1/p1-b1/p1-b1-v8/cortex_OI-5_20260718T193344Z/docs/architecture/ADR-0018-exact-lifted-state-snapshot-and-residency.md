# ADR-0018: Exact lifted-state snapshot and residency

**Status:** Accepted  
**Date:** 2026-07-18

## Context

ADR-0005 requires a versioned snapshot of the complete lifted object and
compatibility with the frozen CP12 snapshot and CP17 residency behavior. OI-1
and OI-2 now provide the complete retained state, its storage-independent
`OrthadCanonicalV1` encoding, and exact version-bound queries.

The persistence format must not adopt the deferred seed-replay tiers, discard
the exact primitive word, omit hierarchy content, or turn cache residency into
simulation authority.

## Decision

OI-3 adds one exact baseline format, `OrthadSnapshotV1`, and a residency
container that can hold either one validated `LiftedState` or its exact
snapshot. Persistence may encode, validate, evict, and restore the aggregate;
it cannot set an individual component or supply a primitive.

### Orthad snapshot payload

The snapshot byte stream is, in order:

```text
ASCII "CORTEX-ORTHAD-SNAPSHOT" followed by 00
snapshot format byte 01
32-byte Orthad v1.3 rule-lock SHA-256
cell-binding format byte 01
source zone key, big-endian u64
source local commit id, big-endian u64
source CP12 phase fingerprint, big-endian u64
source CP12 world fingerprint, big-endian u64
lifted-state commit version as an ADR-0014 canonical natural
minimal unsigned LEB128 OrthadCanonicalV1 byte length
complete OrthadCanonicalV1 bytes
32-byte canonical lifted-state fingerprint
32-byte SHA-256 over every preceding snapshot byte
```

The canonical payload contains the complete exact word, ordered completed
layers, active layer, relation constructor, both chart descriptors, and both
typed transfer descriptors. The snapshot therefore stores enough information
to restore all six components without replay, hashes as content substitutes,
or a physical-storage assumption.

Decode requires exact magic, format, rule lock, binding, minimal numeric
encodings, component order, lengths, checksum, canonical fingerprint, and end
of input. It constructs a private candidate, validates the complete structure,
re-encodes it byte-for-byte, and replays the retained word from the accepted
initial state as a semantic negative control before publication. A valid
checksum over a mathematically inconsistent candidate is still rejected.

The commit version must equal the retained word length. Restore publishes the
complete candidate or nothing.

### CP12 extension boundary

The frozen CP12 encoder, decoder, ABI, fixtures, and package remain unchanged.
An integrated cell snapshot is formed by appending this extension to the exact
CP12 byte prefix:

```text
unmodified CP12 bytes
ASCII "CORTEX-ORTHAD-CP12-EXT" followed by 00
extension format byte 01
minimal unsigned LEB128 OrthadSnapshotV1 length
OrthadSnapshotV1 bytes
```

The CP12 prefix length remains the `total_size` stored by CP12. New code splits
the prefix at that exact boundary and passes only that byte-identical prefix to
the existing CP12 decoder. A bare CP12 snapshot is recognized as legacy-only;
it is not silently promoted into a full lifted state. Promotion requires a
separate explicit migration input.

The extension checks the supplied CP12 receipt binding. Its zone key and local
commit id must also agree with the values in the CP12 prefix. CP12 semantic and
CRC validation remains the responsibility of the unchanged CP12 decoder.

### Residency

`LiftedResidency` has exactly two operational states:

- resident: one validated `LiftedState`, no authoritative snapshot substitute;
- evicted: no resident state and one exact `OrthadSnapshotV1`.

Eviction performs encode, full decode validation, version and fingerprint
comparison, then atomically drops the resident object. Restore validates a
candidate before atomically replacing the evicted form. Failed eviction,
restore, or installed-snapshot validation leaves the prior residency state
unchanged.

Eviction and restore execute zero ticks. A resident container may request one
ordinary self-emitted tick; an evicted container cannot advance. Independent
containers have independent residency and advancement.

No cache tier, automatic promotion, seed replay, geometric checkpoint, or
zero-byte view policy is adopted by this ADR.

## Consequences

- OI-3 stores the logical object rather than Rust layout, limb capacity, or
  cache state.
- The CP12 executable substrate remains byte-stable and separately decodable.
- Wrong-cell, wrong-rule, corrupt, truncated, stale, and semantic-corruption
  restores fail without publication.
- Snapshot validation is deliberately exact and may be linear in the retained
  word for OI-3. A faster policy requires a later ADR with equivalent negative
  controls.
- Residency affects memory presence only. It does not alter recurrence,
  version, fingerprint, query results, or the executed operator prefix.

## Verification

- Golden snapshot bytes and hashes at ticks 0, 15, 45, and 103.
- Exact round-trip and destroy/load/continue equivalence at canonical
  checkpoints.
- Byte-identical canonical encoding, fingerprint, version, word, points,
  relations, charts, and transfers before and after restore.
- Corrupt magic, format, rule lock, binding, length, number normalization,
  word padding, component, fingerprint, checksum, and trailing bytes fail.
- A semantically corrupted candidate with a recomputed fingerprint and
  checksum still fails recurrence replay.
- A bare CP12 prefix remains byte-identical and is classified legacy-only.
- Appending and splitting the extension returns the exact original CP12 prefix.
- Evicting one container while another advances preserves independent
  residency; restore executes no tick.
- CP0 through CP20 tests and frozen manifests remain unchanged.
