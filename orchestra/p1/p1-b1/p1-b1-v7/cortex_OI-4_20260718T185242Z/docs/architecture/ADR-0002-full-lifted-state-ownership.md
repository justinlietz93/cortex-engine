# ADR-0002: Full lifted-state ownership

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The old executable kernel retained a local active-axis surface. The completed
object retains six mutually constrained components. Allowing separate crates or
Cortex systems to mutate those components would create partial ticks and split
authority.

## Decision

A new `orthad-core` crate will own one aggregate `LiftedState`:

| Component | Owning module | Sole mutation path |
|---|---|---|
| `Xi` | `orthad_core::custody` | `orthad_core::tick` |
| `P` | `orthad_core::relation` | `orthad_core::tick` |
| `OmegaPlus` | `orthad_core::charts` | `orthad_core::tick` |
| `OmegaMinus` | `orthad_core::charts` | `orthad_core::tick` |
| `TransferPlusToMinus` | `orthad_core::transfers` | `orthad_core::tick` |
| `TransferMinusToPlus` | `orthad_core::transfers` | `orthad_core::tick` |

The modules are internal responsibility boundaries, not independent retained
authorities. Only `LiftedState` is committed. No public setter exists for an
individual component.

`orthad-persistence` may encode and restore a complete state but does not own
it. A Cortex adapter may hold an immutable versioned view but cannot mutate it.
Whether a component is materialized, compressed, or generated does not change
its semantic ownership. A `TickWorkspace` is non-authoritative scratch storage,
not a seventh component or an alternative owner.

## Consequences

- The entire lifted object has one version and one fingerprint domain.
- Component caches are disposable and cannot become hidden authorities.
- CP-era local state enters through a versioned migration adapter, never by
  pretending to be the full object.

## Verification

- Compile-time visibility tests reject direct component mutation.
- Every successful tick increments one lifted-state version.
- Fault injection between component updates publishes no partial state.
- Snapshot restore produces the same full-state fingerprint and exact queries.
