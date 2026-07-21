# ADR 0019: Canonical World Lattice, Identity, and Fixed-Point Profile

## Status

Accepted for v0

## Context

The earlier ADRs established stable zones, generational handles, and packed fields but left exact widths and layouts open. Those choices affect address range, persistence, cache behavior, migration, and arithmetic determinism. They must be identical across the engine.

## Decision

Adopt the exact world schema in `spec/WORLD_SCHEMA_V0.md`:

- 32-cell zone edge;
- collision-free 21-bit signed coordinate packing per axis;
- 32×32 surface site lattice and optional 32³ volume address lattice;
- signed Q16.16 local position and velocity;
- stable global `u64 ObjectKey` plus local `(slot,generation)` handles;
- 2,048 object slots and 4,096 deterministic lookup buckets per zone;
- lowest-free-slot allocation;
- canonical occupancy order by `ObjectKey`;
- 8,192 explicit local relation slots.

## Rationale

A power-of-two zone edge gives exact local indexing and normalization. Local fixed-point coordinates avoid storing large global values on every object. Stable object keys survive zone transfer, while local handles retain compact hot access and stale-reference detection. A fixed open-addressed index avoids randomized hashing and tick-time growth.

## Invariants

- Zone-key packing is reversible within the declared range.
- Local normalization preserves exact global fixed-point position.
- Runtime slot reuse always changes generation.
- Stable identity never derives from slot, pointer, or hash collision.
- Generated identity uses exact 128-bit field composition, not a probabilistic hash.
- Dense storage is field-specific; there is no universal 32³ cell struct.

## Alternatives considered

### Global `i64` position on every entity

Rejected for the hot v0 layout. It increases bandwidth and still requires a zone index for local access.

### Floating-point authoritative position

Rejected because cross-build rounding and compiler behavior would enter replay.

### UUID identity for every object

Rejected for the hot path because a deterministic monotonic 64-bit key is sufficient and cheaper.

### Standard `HashMap`

Rejected because randomized hashing, allocation, resize, and iteration semantics do not match the bounded deterministic contract.

## Verification gate

- exhaustive surface and volume index round trips;
- zone pack/unpack boundary and randomized tests;
- fixed-point cross-zone normalization property tests;
- stale-handle and generation-wrap tests;
- full-capacity lookup probe and rebuild tests;
- measured v0 zone-store memory report.
