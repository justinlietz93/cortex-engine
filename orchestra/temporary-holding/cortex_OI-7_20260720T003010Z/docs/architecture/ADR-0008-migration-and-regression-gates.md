# ADR-0008: Migration and regression gates

**Status:** Accepted  
**Date:** 2026-07-18

## Context

CP0 through CP20 is a tested substrate. Its local-axis and inert integration
surfaces cannot define the new architecture, but removing them without staged
equivalence gates would destroy useful behavioral evidence.

## Decision

Migration is additive until the full port passes all gates:

| Gate | Required evidence |
|---|---|
| M0 Authority | One active documentation root and historical/source classification complete |
| M1 Core | Immutable pre-tick sibling transition, canonical full-state fingerprint, arbitrary-width exact arithmetic, exact word, first-step, first-layer, 10,000-tick, runner-composition, and selector negative controls pass |
| M2 Views | Every required point, relation, chart, and transfer query matches the exact reference |
| M3 Persistence | Round-trip, continuation, corruption, version, and residency tests pass |
| M4 Cortex boundary | No primitive input, component setter, query side effect, gameplay scheduler mutation, or host-cadence recurrence input exists |
| M5 World admission | Versioned policy validation and rollback controls pass before any mapping is enabled |
| M6 Regression | Existing CP0 through CP20 native and Rust suites remain green |
| M7 Deep oracle | The accepted one-billion-tick record and layer checkpoints match exactly |

Legacy proxy and `NotDerived` production surfaces may be removed only after M1
through M6 pass through the replacement port. Historical fixtures and explicit
negative controls may retain old names when their purpose is documented.

The migration does not rename the work CP21. It is the Orthad Integration (`OI`)
track and leaves the CP record intact.

## Consequences

- Compatibility is demonstrated, not assumed.
- A fast implementation cannot ship if exact-view or authority tests fail.
- Old documents remain provenance while old production placeholders are
  retired deliberately.

## Verification

- CI reports each gate separately and records reference artifact hashes.
- Deliberate failures of every negative control are observed before sign-off.
- Removal audit finds no production proxy, fallback recurrence, external
  primitive dispatcher, or undocumented dual-read path.
