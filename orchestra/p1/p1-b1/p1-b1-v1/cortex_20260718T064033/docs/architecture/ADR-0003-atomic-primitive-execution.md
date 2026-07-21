# ADR-0003: Atomic primitive execution

**Status:** Accepted  
**Date:** 2026-07-18

## Context

The accepted recurrence makes primitive selection endogenous to `Xi`. The
relation hierarchy, both charts, and both transfers describe the same tick and
cannot lag custody or one another.

## Decision

`orthad_core::step` performs exactly one transaction:

1. Inspect the current exact `Xi` and select one primitive with `B > Q > L`
   priority.
2. Advance `Xi` under that selected primitive.
3. Apply the same primitive to the hierarchy and common relation.
4. Update both opposed chart presentations.
5. Update both directed transfers.
6. Validate the candidate lifted state and publish all six components together.

No caller can supply `B`, `Q`, or `L`. A receipt may report the internally
selected primitive after commit, but it cannot be replayed as an instruction.

Primitive semantics follow the implementation handoff:

- `B` refines only the active layer with `f_B = u/(u+v)` and advances custody.
- `Q` multiplies the active axis by `i`; completed layers remain unchanged.
- `L` appends the active layer and opens a new active layer `(0,1)`.

If allocation, validation, arithmetic, or publication fails, the pre-tick state
and version remain unchanged.

## Consequences

- There is no independently scheduled chart or transfer maintenance pass.
- Batch advancement is repeated atomic ticks, not one partially observable
  multi-tick mutation.
- Cortex never acts as a primitive dispatcher.

## Verification

- First `B`, first `Q`, first `L`, post-`L B`, post-`L Q`, and second-`L`
  fixtures match exactly.
- Failure is injected after each candidate stage and leaves every component and
  fingerprint unchanged.
- An API test proves that no production call accepts a primitive argument.
- Negative controls reject external words, RST grammar, and altered update
  order.
