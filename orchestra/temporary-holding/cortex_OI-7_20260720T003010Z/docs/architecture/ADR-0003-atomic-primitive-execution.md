# ADR-0003: Atomic pre-tick primitive execution

**Status:** Accepted  
**Date:** 2026-07-18  
**Amended:** 2026-07-18, OI-0 closeout correction

## Context

The accepted recurrence makes primitive emission endogenous to `Xi`. The
relation hierarchy, both charts, and both transfers describe the same tick and
cannot lag custody or one another.

An ordered implementation description that advances `Xi` before updating the
other components is hazardous. It can be read as permission to inspect
post-tick custody while computing a same-tick structural update. In particular,
a `B` tick must insert the factor

```text
f_B = u_t / (u_t + v_t)
```

from the immutable pre-tick pair, even though custody advances to
`(v_t, u_t + v_t)` in the same transaction.

## Decision

The sole semantic transition is:

```text
next_state = tick(current_state)
```

It is never:

```text
next_state = tick(current_state, chosen_operator)
```

An implementation may also receive a non-authoritative workspace, but no
caller, runner, scheduler, Cortex subsystem, Orthad component, callback, or API
argument may supply or influence a primitive.

For one immutable pre-tick state, let

```text
U_t = sigma(Xi_t), where U_t is exactly one of B, Q, or L
LiftedState_(t+1) = F(LiftedState_t, U_t)
```

`Xi_t` self-emits `U_t` according to the accepted recurrence and strict
`B > Q > L` priority. All six candidate components are sibling results of that
same pure transition:

```text
candidate.Xi                    = F_Xi(LiftedState_t, U_t)
candidate.P                     = F_P(LiftedState_t, U_t)
candidate.OmegaPlus             = F_OmegaPlus(LiftedState_t, U_t)
candidate.OmegaMinus            = F_OmegaMinus(LiftedState_t, U_t)
candidate.TransferPlusToMinus   = F_PlusToMinus(LiftedState_t, U_t)
candidate.TransferMinusToPlus   = F_MinusToPlus(LiftedState_t, U_t)
```

The operational order is:

1. Read one immutable pre-tick `LiftedState_t`.
2. Let `Xi_t` self-emit `U_t` under the accepted recurrence.
3. Compute every candidate component solely from `LiftedState_t` and that same
   `U_t`.
4. For `B`, compute `f_B` from `q_t`, never from `q_(t+1)`.
5. Validate the complete candidate `LiftedState_(t+1)`.
6. Atomically publish all six components, the appended word symbol, the new
   version, fingerprint, and receipt, or publish nothing.

Candidate builders may share immutable intermediate values derived from
`LiftedState_t`. No component may read a published or partially updated
candidate component. The numbered order in the implementation handoff is a
logical description of one tick, not authorization for sequential in-place
mutation. This amendment makes that accepted mathematics operationally
unambiguous.

Primitive semantics remain unchanged:

- `B` refines only the active layer with
  `f_B = u_t / (u_t + v_t)` and advances custody from
  `(u_t, v_t)` to `(v_t, u_t + v_t)`.
- `Q` multiplies the pre-tick active axis by `i`; completed layers remain
  unchanged.
- `L` appends the pre-tick active layer and opens a new active layer `(0,1)`.

The exact ordered word appends the self-emitted `U_t` only as part of a
successful commit. A receipt reports `U_t` after commit; it is evidence and
cannot be replayed as an instruction.

If provisioning, allocation, validation, arithmetic, fingerprinting, or
publication fails, the pre-tick lifted state, word, version, fingerprint, and
receipt remain unchanged. A retry starts from the same state and therefore
self-emits the same operator.

## Consequences

- There is no external operator picker and no independently scheduled chart or
  transfer maintenance pass.
- Batch advancement is repeated atomic ticks, not one partially observable
  multi-tick mutation.
- Mutable in-place component sequencing is not a valid implementation of the
  transition.
- Cortex never acts as a primitive dispatcher.

## Verification

- First `B`, first `Q`, first `L`, post-`L B`, post-`L Q`, and second-`L`
  fixtures match exactly.
- A `B` fixture poisons or substitutes `q_(t+1)` and proves that the inserted
  refinement still comes only from `q_t`.
- Instrumented candidate builders prove that all six read the same immutable
  pre-tick state and same self-emitted primitive.
- Failure is injected after each candidate stage and leaves every component,
  word byte, version, fingerprint, and receipt unchanged.
- API and dependency tests prove that no production call accepts a primitive
  argument or an externally supplied word.
- Negative controls reject an external picker, a post-update custody read,
  partial publication, RST grammar, and altered update order.
