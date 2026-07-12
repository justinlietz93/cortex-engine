# ADR 0022: Capacity and Overflow Contract

## Status

Accepted for v0

## Context

Fixed-capacity storage improves performance only if exhaustion behavior is also defined. Hidden growth and silent loss would violate both determinism and the permanent-consequence model.

## Decision

Adopt the exact capacities and three-outcome overflow model in `spec/CAPACITY_BUDGET_V0.md`:

- hard fault for violated internal invariants or promised budgets;
- deterministic deferral for accepted bounded work;
- explicit rejection for requests that cannot be admitted.

No authoritative queue uses drop-oldest, drop-newest, or implicit heap growth.

## Invariants

- Capacity is validated before commit.
- Deferral retains an authoritative cursor.
- Rejection is an accepted journaled decision.
- Hard fault leaves Xi and world state unchanged.
- Profile-capacity changes receive version and replay review because they can alter admission order.

## Alternatives considered

### Grow containers as needed

Rejected because allocation and memory growth would enter hot execution and failure behavior.

### Silent degradation

Rejected because a lost boundary effect, mutation, or generation request changes world history without evidence.

### Treat all exhaustion as fatal

Rejected because expected full-world conditions such as a full spawn store are legitimate game outcomes.

## Verification gate

- exact-boundary and one-past-boundary tests for every capacity;
- deferral resume equality;
- request-rejection journal fixtures;
- journal backpressure fixture;
- target-machine memory report under default and hard active-zone limits.
