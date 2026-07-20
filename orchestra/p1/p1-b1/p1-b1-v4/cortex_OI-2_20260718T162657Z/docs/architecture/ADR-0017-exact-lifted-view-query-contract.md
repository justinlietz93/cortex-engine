# ADR-0017: Exact lifted-view query contract

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-1 owns and advances the complete six-component `LiftedState`. OI-2 must now
make its primary relation, points, opposed charts, and directed transfers
exactly observable without creating a second authority or enumerating the full
relation grid.

The same numerical point can occur in different layers, especially each
layer's zero. A coordinate alone therefore cannot identify a retained
placement. Invalid references also cannot be reported as ordinary negative
relation membership because that would make missing structure indistinguishable
from a lawful `false` result.

ADR-0004 already requires exact reconstruction. ADR-0011 still defers zero-byte
view storage. This decision fixes the OI-2 public semantics and observation
boundary without adopting that deferred optimization.

## Decision

### Ownership and observation boundary

Exact view queries remain read-only surfaces owned by `orthad-core` and backed
by one committed `LiftedState`. They do not form a second retained store and
have no setters. A query may borrow non-authoritative scratch space or a
disposable cache, but it may not:

- tick the state or request a tick;
- choose, predictively substitute, veto, or replay a primitive;
- mutate a layer, chart, transfer, word, version, or fingerprint;
- make cache residency part of an answer;
- return an approximation where an exact value is required.

Every query observes one immutable committed version. Concurrent publication of
a later state cannot splice components from two versions into one result.

### Canonical identities

A primary point is identified by a checked pair:

```text
PointRef = (layer_ordinal, point_ordinal)
```

Layers are ordered exactly as retained:

```text
0 .. A-1  completed layers
A         active layer
```

The layer ordinal is part of point identity even when two layers contain equal
Gaussian-rational values. Within a valid layer, the point ordinal addresses the
ordered tuple `D = (x_0, ..., x_(n-1))`.

Chart-local point types retain the same underlying `PointRef` while recording
whether the value is presented in the plus or minus chart. The two transfer
directions use distinct source and target types. Equal point maps do not erase
that direction typing.

### Required query surface

| Query | Exact result |
|---|---|
| completed-layer count | `A` and the checked active-layer ordinal |
| point count | exact `n` for any valid layer |
| primary point | normalized `GaussianRational` at a valid `PointRef` |
| same-layer membership | `true` exactly when both references share a layer and `r < s` |
| cross-layer membership | `true` for every valid ordered pair whose layer ordinals differ |
| plus-chart image | typed plus value `x_r` for base reference `(layer, r)` |
| minus-chart image | typed minus value `x_(n-1-r)` for the same base reference |
| plus-to-minus image | `T(+→-) = iota_- ∘ iota_+^(-1)` with typed plus input and minus output |
| minus-to-plus image | `T(-→+) = iota_+ ∘ iota_-^(-1)` with typed minus input and plus output |

For a base reference `(layer, r)`, plus-to-minus maps the plus presentation
`x_r` to the minus presentation `x_(n-1-r)` of that same base point.
Minus-to-plus is its typed inverse. In the accepted reversal realization, each
direction is also an involution when composed with its opposite typed copy.

Chart and transfer action on a relation pair is factorwise: each endpoint is
mapped independently under the same chart or typed transfer. No relation query
may select a subset of a mixed block. For distinct valid layers, both directed
Cartesian placements are present.

### Errors are not negative membership

An out-of-range layer, out-of-range point, malformed typed chart reference,
same-layer input to the cross-layer query, cross-layer input to the same-layer
query, or mismatched observation binding returns a typed query error.

`false` is reserved for a valid same-layer pair that does not satisfy `r < s`.
A missing mixed Cartesian placement is an invalid implementation, not a valid
`false` answer.

### Exact observations and receipts

A public result is wrapped in an immutable exact observation:

```text
ExactObservation<T> = (state_version, state_fingerprint, normalized_query, value)
```

`state_version` and the `OrthadCanonicalV1` fingerprint identify the committed
state that answered the query. `normalized_query` retains typed layer, point,
chart, and direction inputs. `value` is an exact normalized scalar, point,
membership result, or typed image.

An observation is evidence, not authority. Replaying it cannot tick or mutate
Orthad. Observation formatting, allocation layout, and optional caches are
excluded from the lifted-state fingerprint.

### Representation

OI-2 may answer from the ordered hierarchy and explicit typed view descriptors
without materializing every relation pair. It must retain enough explicit
structure to validate every answer and to compare against an explicit offline
reference model.

This ADR does not authorize cardinality-only, hash-only, primitive-word-only,
coordinate-only, or zero-byte view storage. It does not supersede ADR-0011.

## Consequences

- Repeated numerical values in different layers remain distinct retained
  placements.
- Relation membership is exact and can be answered without allocating the
  Cartesian relation grid.
- Plus and minus chart images cannot be silently conflated.
- The two transfer directions remain type-distinct even though both use the
  accepted reversal realization.
- OI-4 can consume versioned exact observations without acquiring tick or
  component-mutation authority.

## Verification

At the initial state, first `B`, first `Q`, first `L`, first post-`L B`, first
post-`L Q`, and second `L` checkpoints:

- compare every layer size and every exact point with the accepted fixtures;
- exhaust every valid same-layer ordered pair and require membership exactly
  when `r < s`;
- exhaust every valid cross-layer ordered pair in both directions and require
  membership;
- compare plus and minus images for every point;
- compare both typed transfer images for every point;
- require chart consistency, transfer inverse, and transfer involution
  residuals to be zero;
- require all completed-layer bytes and values to remain unchanged after later
  `B` and `Q` ticks;
- require repeated queries, cache eviction, and different query orders to
  return identical normalized observations;
- require queries to leave word, version, fingerprint, and all six components
  unchanged.

Negative controls must detect a missing mixed pair, coordinate-only layer
collapse, reversed plus chart, stale or non-reversed minus chart, swapped
transfer direction types, corrupted retained point, invalid-reference-as-false
behavior, and any query path that advances the state.
