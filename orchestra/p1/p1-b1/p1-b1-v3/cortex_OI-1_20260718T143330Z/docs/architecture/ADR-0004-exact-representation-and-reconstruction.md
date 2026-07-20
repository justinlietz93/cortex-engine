# ADR-0004: Exact representation and reconstruction

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The lifted object can become large. The handoff permits lazy reconstruction but
rejects cardinality-only substitutes and lossy projections.

## Decision

The canonical semantics are exact even when physical storage is compressed or
lazy. The implementation must answer, without approximation:

- primitive custody and selector state;
- completed and active layers;
- every point in every layer;
- every within-layer and cross-layer relation query;
- every plus-chart and minus-chart image;
- every image in both directed transfers;
- a deterministic full-state fingerprint;
- snapshot, restore, and continuation.

`P` is represented semantically by the ordered completed axis relations plus
the active axis. Cross-layer blocks follow the accepted full directed Cartesian
placement. The plus chart is factorwise identity; the minus chart is factorwise
reversal; transfers are derived from the accepted chart composition.

Lazy generation, memoization, replay, and compression are permitted only when
they are observationally identical to an explicit exact reference model. A
cache miss, eviction, or process restart cannot change an answer.

ADR-0014 defines the storage-independent canonical fingerprint encoding.
ADR-0015 defines the exact arithmetic backend. This ADR still does not approve
zero-byte physical view storage; ADR-0011 keeps that optimization deferred.

## Consequences

- Counts, hashes, and fingerprints are witnesses, not substitutes for queryable
  mathematical content.
- Approximate values may be exposed only through explicitly non-authoritative
  telemetry APIs.
- Performance gates cannot relax exactness gates.

## Verification

- Explicit and lazy models are differentially tested over all handoff fixtures.
- Old-layer mutation, chart-consistency, transfer-inverse, and transfer-
  naturality residuals remain zero.
- Random exact queries before and after cache eviction, snapshot restore, and
  replay return identical normalized values.
- Canonical encodings and fingerprints satisfy ADR-0014 across explicit and
  lazy representations.
- Negative controls reject cardinality-only, floating-point, truncated, and
  hash-only implementations.
