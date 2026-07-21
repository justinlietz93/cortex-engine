## Verdict: **OI-0 passes, with one load-bearing correction before OI-1**

This is a genuine authority migration, not a rearrangement of folders.

I independently verified:

* `docs/architecture/` is the sole active architecture tree.
* The root README now starts from the complete six-component lifted state.
* The nested Cortex tree is explicitly classified as workflow provenance.
* Orthad v1.3 is correctly placed above the implementation handoff, active ADRs, CP0–CP20, Fable proposals, and historical records.
* Fable’s persistence tiers, zero-byte views, bit-window selector, and global query whitelist were deferred rather than silently adopted.
* No active status text says the primary relation, charts, transfers, or recurrence remain underived.
* Historical copies are byte-identical:

  * 33 Cortex v4 files
  * 18 VDM files
  * 42 retrospective files
  * 81 CP0–CP20 documentation files
  * the original root README
* All supplied checksum inventories verify:

  * 432 documentation files
  * 502 CP20 package files
  * 221 expanded Orthad handoff files
  * all 6 Orthad v1.3 control files
* Both the returned ZIP and retained `archive.zip` pass ZIP integrity checks.
* I reran `make check`; all native CP0–CP20 audits and tests passed.
* Rust remains untested because this environment also has no `cargo`.

The reviewed archive SHA-256 is:

```text
8edf60b95e8b587842f9454afc8040cb2be85e02424550f720d1cbe39c9b5a02
```

## Required correction: pre-tick state and operator self-emission semantics

`ADR-0003` currently uses an ordered description resembling:

1. select the primitive;
2. advance `Xi`;
3. update the hierarchy and relation.

This creates two implementation hazards.

First, there is no external selection or picking of an operator. The current primitive state determines and emits its own next operator according to the accepted recurrence:

[
U_t=\sigma(\Xi_t),
\qquad U_t\in{B,Q,L}.
]

No caller, runner, scheduler, Cortex subsystem, Orthad component, or API argument may choose among (B), (Q), and (L). A caller may request one tick, but the object itself determines what that tick is.

The public transition must therefore have the conceptual form:

```text
next_state = tick(current_state)
```

and never:

```text
next_state = tick(current_state, chosen_operator)
```

Second, every component of the next lifted state must be computed from one immutable pre-tick state and the operator that state self-emits.

For a (B)-tick, the inserted refinement factor is determined by the pre-tick pair:

[
f_B=\frac{u_t}{u_t+v_t},
]

while custody advances during that same atomic transition:

[
(u_t,v_t)\mapsto(v_t,u_t+v_t).
]

The accepted reference implementation derives the hierarchy update from the old pair before replacing the primitive state. A literal implementation that advances (\Xi) first and then reads its pair could insert the wrong point.

Revise the decision to state explicitly:

```text
1. Read one immutable pre-tick LiftedState_t.
2. Let Xi_t self-emit U_t according to its accepted recurrence.
3. Compute every candidate component of LiftedState_(t+1)
   solely from LiftedState_t and that same self-emitted U_t.
4. For B, compute f_B from q_t, never from q_(t+1).
5. Validate the complete candidate LiftedState_(t+1).
6. Atomically publish all six components or publish nothing.
```

Equivalently, all six candidate components must be sibling results of the same transition:

[
\widehat{\Xi}_{t+1}
===================

F!\left(\widehat{\Xi}_t,U_t\right),
\qquad
U_t=\sigma(\Xi_t),
]

where

[
\widehat{\Xi}_t=
\left(
\Xi_t,
P_t,
\Omega_t^+,
\Omega_t^-,
T_t^{+\to-},
T_t^{-\to+}
\right).
]

No component may be computed from a partially updated candidate state.

This does not alter the accepted mathematics. It makes the mathematics operationally unambiguous and prevents an implementation from introducing either an external operator picker or an incorrect post-update read.

## Two ADRs needed before coding OI-1

### Canonical fingerprint encoding

OI-1 requires a full-state fingerprint, but the canonical logical serialization has not yet been specified.

The fingerprint must not depend on:

* cache residency;
* materialized versus lazy views;
* limb capacity or allocation slack;
* hash-map iteration order;
* memoization order;
* the chosen physical storage backend.

Add an ADR defining the normalized mathematical encoding used to fingerprint the complete lifted state.

The encoding must represent the logical object, not incidental memory layout.

### Exact arithmetic backend

OI-1 requires exact operator self-determination and the 10,000-tick oracle. The project must therefore decide how arbitrary-width pair values, products, rationals, and Gaussian rationals are represented.

The ADR should decide:

* whether CP11’s caller-provisioned limb model is extended;
* whether a new internal arbitrary-width integer implementation is used;
* allocation and provisioning-failure behavior;
* canonical normalization of rational points;
* FFI ownership and snapshot encoding;
* differential testing against the accepted Python reference.

This decision cannot remain postponed once OI-1 implementation begins.

## One boundary to keep visible

`ADR-0006` says an engine-owned runner may request a step and leaves “when an engine instance advances” to integration policy. That is acceptable for OI-0, but it must be resolved before Cortex coupling.

A runner may request that the object advance one tick. It may not supply, influence, predictively substitute, or override the operator.

Operational pausing may change only how many ticks have been executed. Host time, frame cadence, job cadence, world causes, asset completion, and gameplay activity must never enter the recurrence or alter the generated operator sequence.

This should become an explicit runner/execution ADR rather than remaining implicit.

With the `ADR-0003` correction and those next implementation decisions, the repository is properly positioned to begin the full lifted-object engine rather than another discovery cycle.
