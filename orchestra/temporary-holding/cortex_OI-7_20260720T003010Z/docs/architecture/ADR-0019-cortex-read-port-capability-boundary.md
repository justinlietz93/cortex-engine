# ADR-0019: Cortex read-port capability boundary

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-1 through OI-3 provide an exact lifted state, typed exact queries, and
complete persistence. Cortex now needs those observations without acquiring a
dependency path to Orthad execution, primitive receipts, persistence, or
component ownership.

Depending directly on `orthad-core` from the gameplay-facing port would make
the correct API a matter of convention. The dependency would also contain
`LiftedState::tick`, the finite runner, persistence, and primitive types even if
the first port implementation did not call them.

Fable's proposed `XiPort` also included tick and snapshot methods and proposed a
global query whitelist. Those details conflict with ADR-0006 or remain deferred
by ADR-0013, so they are not adopted.

## Decision

OI-4 introduces two `no_std` crates with this production dependency graph:

```text
cortex-port -> orthad-read-contract -> orthad-arithmetic
orthad-core  -> orthad-read-contract -> orthad-arithmetic
```

`cortex-port` has no direct or transitive dependency on `orthad-core`. It
therefore cannot name or call `LiftedState::tick`, `run_ticks`, persistence,
residency, primitive receipts, or component accessors. `orthad-core` implements
the exact read-source contract for a validated committed `LiftedState`.

The production `CortexReadPort` owns no lifted state. It retains only:

- an immutable reference to an exact read source;
- the complete state version captured at bind time; and
- the complete canonical state fingerprint captured at bind time.

The source reference is private and is not returned by the port. A port can be
bound to the source's current identity or to an explicitly expected identity.
An expected-version or expected-fingerprint mismatch fails before a port is
published.

Each read produces one immutable `ReadObservation` containing:

- read-contract version 1;
- the exact lifted-state version and fingerprint;
- the normalized requested query; and
- a typed exact value whose variant must match that query.

Every observation is checked against the port's captured identity and requested
query before it is returned. A source that substitutes a binding, query, or
value type fails closed.

The OI-4 query set is exactly the OI-2 mathematical read surface:

- layer summary and point count;
- primary point;
- same-layer and cross-layer membership;
- both chart point images;
- both directed transfer point images;
- both chart relation images; and
- both directed transfer relation images.

Layer and point ordinals cross the Cortex boundary as `u64` and are converted
to internal indices with checked conversions. Plus and minus transfer sources
remain distinct Rust types.

The port exposes no primitive state, primitive word, candidate operator,
primitive receipt, component setter, snapshot, residency action, runner,
world intent, cause, frame, time, job, or asset-completion input. It has no
advancement method. Query ordering and repetition cannot mutate Orthad or
execute a tick.

This query set is a capability contract, not a global world-policy whitelist.
OI-5 remains responsible for separately ratified policy-specific query
declarations and world admission.

### Proxy retirement boundary

The active integration surface is `cortex-port::CortexReadPort`. The frozen
`qbl-engine-cp20` copy of `InertXiPort` and its legacy `NotDerived` enum remain
unchanged only as CP7 through CP20 executable regression evidence. They are not
an active production port and must not be imported by new Cortex integration.

Removing those symbols from the frozen CP package would destroy the M6 baseline
without strengthening the active boundary. Their retirement is therefore an
authority and dependency cut: active code uses the new port, while the old
symbols remain confined to the explicitly classified substrate and historical
fixtures.

## Consequences

- Cortex receives the complete exact observation surface without execution or
  persistence capability.
- The Orthad runner stays engine-owned and outside the gameplay dependency
  graph.
- Stale reads and source substitution are typed failures rather than false
  values.
- OI-4 does not invent a world mapping or adopt a global query whitelist.
- CP0 through CP20 remains byte-stable and independently executable.

## Verification

- `cargo tree -p cortex-port` contains only `orthad-read-contract` and
  `orthad-arithmetic` beneath the port.
- Compile-fail controls prove there is no port advancement method, host-input
  query argument, or source accessor.
- All thirteen exact query variants return contract-versioned observations at
  one version and fingerprint.
- Stale version, stale fingerprint, wrong binding, wrong query, wrong value
  type, invalid index, and wrong transfer direction fail closed.
- Reordered, repeated, and interleaved queries leave canonical state, word,
  version, fingerprint, and explicitly advanced operator prefix unchanged.
- An active-source audit finds no `InertXiPort`, `XiPortStatus`, `NotDerived`,
  primitive dispatcher, component setter, or fallback recurrence in the OI-4
  Rust workspace.
- CP0 through CP20 native and Rust regressions remain green without modifying
  the frozen package.
