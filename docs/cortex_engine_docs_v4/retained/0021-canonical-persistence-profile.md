# ADR 0021: Canonical Persistence and Direct-Load Cache Profile

## Status

Accepted for v0

## Context

The original ADRs correctly aimed for direct zone loading, but raw Rust memory cannot also serve as a portable durable format. The engine needs both fast compatible loading and explicit long-lived persistence without conflating them.

## Decision

Adopt two versioned representations:

1. the canonical little-endian checkpoint and chained journal defined in `spec/PERSISTENCE_FORMAT_V0.md`;
2. an optional 64-byte-aligned `ZoneImageV0` cache whose validity is tied to the exact v0 profile and semantic roots.

The canonical representation is authoritative. The zone image is disposable and may be directly read or mapped only after complete validation.

## Invariants

- Canonical bytes contain no pointers, allocator metadata, or Rust padding.
- Section and record ordering is explicit.
- Per-section corruption uses CRC32C; canonical identity uses BLAKE3-256.
- Journal ring exhaustion causes backpressure, never record loss.
- A packed-cache failure falls back to canonical reconstruction.
- Migration rewrites a complete new checkpoint.

## Alternatives considered

### Raw process snapshot

Rejected because addresses, container internals, compiler layout, and open resources are not stable world data.

### Only canonical field-by-field decoding

Rejected as the only path because compatible packed caches can materially reduce zone activation latency.

### Only packed zone images

Rejected because profile changes would strand durable history.

## Verification gate

- byte-exact golden checkpoint and journal fixtures;
- corruption detection for every section and record type;
- continuous versus checkpoint-split replay equality;
- packed-cache invalidation and fallback tests;
- migration fixture preserving semantic hashes.
