# ADR-0014: Canonical lifted-state fingerprint encoding

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-1 requires a deterministic fingerprint of the complete lifted object. A
fingerprint over Rust layout, cache contents, allocator state, or iteration
order would create false differences between mathematically identical states
and false agreement between incomplete projections.

The exact ordered primitive word `W_t` is retained state under Orthad v1.3. A
word count, rolling hash, suffix window, or reconstructed schedule cannot
replace it in the fingerprint input.

## Decision

Define the versioned logical serialization `OrthadCanonicalV1`. The canonical
full-state fingerprint is SHA-256 over exactly this byte stream. Existing
64-bit CP diagnostic fingerprints remain diagnostics and are not substitutes.

### Envelope

The stream begins with these bytes in order:

1. ASCII `CORTEX-ORTHAD-LIFTED-STATE` followed by `00`;
2. encoding version byte `01`;
3. the 32 raw bytes represented by the Orthad v1.3 rule-lock SHA-256
   `23106f22fe176d8d976e37edba209b8f618a0498af5a03e7f4fc5a08d7e86eea`;
4. component count byte `06`;
5. six frames in the fixed order `Xi`, `P`, `OmegaPlus`, `OmegaMinus`,
   `TransferPlusToMinus`, `TransferMinusToPlus`.

Each frame is `tag || payload_length || payload`, where `tag` is respectively
`01` through `06` and `payload_length` is minimal unsigned LEB128. No unknown,
duplicate, missing, or reordered frame is valid V1.

### Canonical scalar encodings

- Counts and lengths use minimal unsigned LEB128. Overlong encodings are
  invalid.
- A natural number is `byte_length || magnitude`, with `byte_length` in
  minimal unsigned LEB128 and `magnitude` in minimal unsigned big-endian form.
  Zero has byte length zero. A nonzero magnitude may not begin with `00`.
- An integer is `sign || natural_magnitude`, where sign `00`, `01`, and `02`
  mean zero, positive, and negative. Sign zero requires zero magnitude; the
  other signs require nonzero magnitude.
- A Gaussian rational is `real_integer || imaginary_integer || denominator`.
  The denominator is a positive natural. The triple is normalized so
  `gcd(abs(real), abs(imaginary), denominator) = 1`. A zero value therefore has
  denominator one. Ordinary rational points use an imaginary numerator of
  zero.
- Text, if a later V1-compatible field requires it, is UTF-8 bytes preceded by
  a minimal unsigned LEB128 byte length. Names, paths, and display labels are
  not part of V1.

These encodings describe mathematical values. They do not expose native limb
order, capacity, allocation slack, pointers, enum layout, or host endianness.

### `Xi` frame

The `Xi` payload encodes, in order:

```text
A, u, v, theta_quarter_turns, k, j, W
```

The first six fields are canonical natural numbers. `theta_quarter_turns` is
the exact carried phase in units of `pi/2`; it is not reduced modulo four.

`W` is `primitive_count || packed_bytes`. `primitive_count` is minimal unsigned
LEB128 and exactly `ceil(primitive_count / 4)` bytes follow. The accepted CP4
two-bit codes are retained: `00` unused, `01` `B`, `10` `Q`, and `11` `L`.
Primitive index `n` occupies bits `2*(n mod 4) + 1 : 2*(n mod 4)` of byte
`n div 4`. Unused high slots in the final byte must be zero. Capacity bytes and
bytes beyond the live prefix are excluded.

### Exact hierarchy and view frames

The `P` payload begins with relation-constructor code `01`, meaning strict
within-layer order plus both full directed Cartesian cross-layer placements.
It then encodes the ordered hierarchy:

```text
completed_layer_count
each completed layer, in order
active layer
```

A layer is `point_count` followed by its ordered canonical Gaussian-rational
points. The completed count must equal `Xi.A`; every layer must satisfy the
accepted axis invariants.

The remaining four frames encode normalized logical view descriptors that
refer to this canonical hierarchy with reference byte `00`:

| Frame | Payload bytes | Logical constructor |
|---|---|---|
| `OmegaPlus` | `01 00` | factorwise identity chart over hierarchy `00` |
| `OmegaMinus` | `02 00` | factorwise reversal chart over hierarchy `00` |
| `TransferPlusToMinus` | `01 02 03 00` | typed plus-to-minus reversal over hierarchy `00` |
| `TransferMinusToPlus` | `02 01 03 00` | typed minus-to-plus reversal over hierarchy `00` |

Here `01` and `02` are the plus and minus chart type codes and `03` is the
accepted reversal transfer constructor. The distinct source and target bytes
keep the two transfers typed even though their accepted point maps coincide.

This is canonical logical graph serialization, not a physical storage
decision. Before hashing, an implementation with explicit or cached views must
validate them against these exact constructors. A lazy implementation and an
explicit implementation therefore emit the same bytes only when every
mathematical component agrees.

### Hashing and use

The engine streams `OrthadCanonicalV1` into an in-repository SHA-256
implementation and returns the 32-byte digest. It need not enumerate relation
pairs because the canonical hierarchy and fixed relation constructor encode
the exact relation without loss.

The fingerprint excludes lifted-state commit version, cache residency,
materialization state, memoization order, hash-table order, allocator and limb
capacity, physical backend, and integrity wrappers. Snapshot containers may
include such operational metadata separately, but snapshots use these same
canonical value encodings for logical state.

Any change to field order, numeric normalization, component constructors,
rule-lock binding, or hash algorithm requires a new encoding version and a
migration decision.

## Consequences

- Equal logical lifted states have equal fingerprints across process restarts,
  backends, cache states, and eager or lazy view strategies.
- The complete word and exact hierarchy are fingerprint inputs; hashes and
  cardinalities are not used as content substitutes.
- A fingerprint does not grant authority. It is a stable witness of a validated
  logical state.

## Verification

- Golden byte-stream and SHA-256 vectors cover the initial state and all
  canonical handoff fixtures.
- Explicit, lazy, differently provisioned, and differently memoized instances
  of the same state produce byte-identical streams and digests.
- Decode then re-encode is byte-identical; nonminimal numbers, dirty word
  padding, invalid normalization, and malformed frames fail closed.
- Flipping any live word symbol, point coordinate, point order, chart
  orientation, transfer direction, or relation constructor changes the stream
  and digest.
- Cache eviction, allocation growth, hash-map insertion order, and snapshot
  restore leave the fingerprint unchanged.
