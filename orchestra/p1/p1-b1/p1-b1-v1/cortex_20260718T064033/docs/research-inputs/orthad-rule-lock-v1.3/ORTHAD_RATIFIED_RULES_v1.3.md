# Orthad Ratified Rules Lock

**Version:** v1.3  
**Status:** ACTIVE — user-ratified 2026-07-18  
**Purpose:** prevent semantic drift across the research agent, research auditor, and Rule Guardian  
**Use:** these exact rules control. Supporting documents may explain them but may not rewrite them.  
**Revision note:** v1.3 preserves ORTHAD-001 through ORTHAD-013 unchanged except ORTHAD-011, which is promoted by user ratification from upstream target to accepted primary-pairing recurrence (v19–v22 arc).

---

## 0. Precedence and change control

### ORTHAD-001 — Authority and rule changes

**Canonical rule**

The user's direct ratification and this active rule lock control over summaries, trunks, ledgers, archives, diagrams, inspiration papers, and agent reconstructions.

A supporting document may reveal a conflict. It may not silently create, weaken, expand, or replace a rule.

A rule changes only through an explicit user-ratified patch that quotes the current text and the proposed replacement.

**Scope**

This rule governs every research, audit, archive-recovery, and Rule Guardian interaction.

**Does not imply**

It does not make supporting documents irrelevant. They remain evidence, provenance, and mathematical source material.

**Compliant example**

> DOCUMENT CONFLICT: an archive says the second chart receives the inverse primitive, but ORTHAD-004 and ORTHAD-005 require the same primitive on both counter-oriented chart states. Score against the active rules.

**Violation examples**

> The trunk lists a possible halt predicate, so the rule must remain open.  
> The archive uses two operators, so ORTHAD-004 should be reinterpreted.

---

## 1. Primitive authority

### ORTHAD-002 — Primitive self-selection

**Canonical rule**

The primitive state

\[
X_t=(A_t,q_t,\theta_t,k_t,j_t,W_t)
\]

alone self-selects exactly one primitive

\[
U_t\in\{B,Q,L\}
\]

from its own current predicates under the strict priority

\[
B>Q>L.
\]

“Custody” names the retained primitive state and its carried history. It is not a separate controller, selector, scheduler, or agent.

**Timing**

Selection occurs from \(X_t\) before the \(t\to t+1\) primitive-and-Orthad tick.

**Does not imply**

The full lifted state, the Orthad, a projection, or an external observer participates in selection.

**Compliant example**

> \(X_t\) satisfies the \(B\)-admission predicate, so \(U_t=B\).

**Violation examples**

> Custody chooses \(B\).  
> The Orthad permits \(Q\).  
> The complete lifted state selects \(L\).

---

### ORTHAD-003 — Primitive-engine independence

**Canonical rule**

The Orthad has no primitive-selection authority.

Removing the Orthad leaves the primitive \(B/Q/L\) evolution of \(X_t\) unchanged.

**Scope**

The Orthad may retain and organize geometry built by the primitive word. It may not drive that word.

**Violation examples**

> The transfer block vetoes \(B\).  
> A chart mismatch forces \(L\).  
> The Orthad chooses the next available primitive.

---

## 2. One operator on two counter-oriented charts

### ORTHAD-004 — Same operator, simultaneous chart mutation

**Canonical rule**

After \(X_t\) selects one primitive \(U_t\), that same \(U_t\) mutates both Orthad chart matrices simultaneously during the local-mutation part of the same atomic tick.

There are not separate chart primitives \(U_t^+\) and \(U_t^-\).

**Formal shell**

\[
(\widetilde\Omega_{t+1}^+,\widetilde\Omega_{t+1}^-)
=
U_t\cdot(\Omega_t^+,\Omega_t^-).
\]

The tilde denotes the post-local-mutation, pre-transfer chart state.

**Does not imply**

The two resulting matrices must contain identical entries.

**Compliant example**

> The same \(B\) acts on \(\Omega_t^+\) and \(\Omega_t^-\) during one tick.

**Violation examples**

> \(B^+\) acts on the positive chart while \(B^-\) acts on the negative chart.  
> The second chart receives \(B^{-1}\).  
> One chart mutates now and the other catches up later.

---

### ORTHAD-005 — Counter-orientation belongs to chart state

**Canonical rule**

The two chart matrices are counter-oriented.

Different local results arise because the same world operation acts on different retained chart states and local frames.

The primitive itself is not split, reversed, inverted, conjugated into a different primitive, or independently chosen for each chart.

**Settled analogy**

Apply the same clockwise-world rotation to two local frames that face opposite ways.

**Open realization**

The exact algebraic encoding of the counter-orientation is part of the primary-pairing construction.

**Does not imply**

It does not settle whether the chart relation is represented by negation, transpose, adjoint, inverse, rotation, duality, or another map.

---

## 3. Pairing-first and the four-block Orthad

### ORTHAD-006 — Pairing-first is structural and same-tick

**Canonical rule**

One common primary relation \(P_t\) non-vacuously generates or constrains the two chart-local blocks and the two directed cross-chart blocks.

Pairing-first is a structural dependency inside one atomic tick. It is not a delayed sequence in which \(P_t\) changes while the matrices remain stale.

The primary relation is not a third lens beside the two chart matrices.

**Block presentation**

\[
\mathcal O_t=
\begin{pmatrix}
\Omega_t^+ & T_t^{-\to+}\\
T_t^{+\to-} & \Omega_t^-
\end{pmatrix}.
\]

The diagonal blocks are the two chart-local presentations. The off-diagonal blocks are the two directed transfers.

**Does not imply**

The four blocks may be independently chosen and then declared consistent.

**Violation examples**

> Update \(P_t\) now and derive the matrices several primitive steps later.  
> Fit the four blocks separately so their terminal projection agrees.

---

### ORTHAD-007 — Transfer timing and directionality

**Canonical rule**

The retained Orthad contains two directed transfer blocks:

\[
T_t^{+\to-},
\qquad
T_t^{-\to+}.
\]

After the same selected primitive has simultaneously mutated both chart matrices, any required cross-chart transfer or reconciliation updates or retains both directed transfer blocks within that same atomic tick.

The transfer stage completes before \(X_{t+1}\) selects the next primitive.

The transfer stage is not another primitive and cannot select, permit, block, veto, replace, or modify the next primitive.

**Meaning of bidirectional**

“Bidirectional” means both directed transfer relations remain represented in the retained Orthad.

It does not require both blocks to carry a nonidentity value on every tick.

**Open realization**

The exact transfer formula is part of the primary-pairing construction.

**Violation examples**

> Transfer occurs several primitive steps later.  
> Only one transfer direction is retained.  
> Transfer decides whether the next primitive is \(Q\) or \(L\).

---

## 4. Evolution and observation boundary

### ORTHAD-008 — No intrinsic halt and no projection inside recurrence

**Canonical rule**

There is no intrinsic halt rule in the primitive engine or the Orthad.

The recurrence continues by repeated self-selection of \(B\), \(Q\), or \(L\).

No projection, terminal readout, candidate comparison, or external-reference matching occurs inside retained evolution.

An experiment may externally inspect or project an exact retained prefix. That external observation does not halt, terminate, choose, alter, or feed back into the primitive or Orthad recurrence.

**Formal distinction**

Retained recurrence:

\[
\widehat X_0\to\widehat X_1\to\widehat X_2\to\cdots
\]

External observation of prefix \(n\):

\[
\widehat X_n\xrightarrow{\Pi_{\mathrm{ext}}}Y_n.
\]

\(\Pi_{\mathrm{ext}}\) is outside the recurrence.

**Violation examples**

> The Orthad halts when the charts agree.  
> Projection ends the computation.  
> A terminal channel determines when the recurrence stops.

---

## 5. Exact word and primitive grammar

### ORTHAD-009 — Exact QBL law and history

**Canonical rule**

The primitive authority is \(B/Q/L\) only.

The strict priority \(B>Q>L\) is reevaluated after every primitive step.

The exact ordered word \(W_t\) is retained state. Counts, compressed runs, \(R/S/T\) macros, fixed windows, clocks, cadences, or externally supplied words do not replace it.

\(L\) carries pair and phase. It does not add a quarter turn.

**Exact first-domain anchor**

\[
W=BQQBBBQBQBBQBBL,
\qquad
q_{\mathrm{floor},0}=(55,89),
\qquad
55\cdot89=4895.
\]

---

## 6. Recovered local kernel and modern structural L

### ORTHAD-010A — Recovered local active-axis kernel

**Evidence class:** recovered legacy kernel, revalidated locally under the current exact first-domain word

\[
B:a\mapsto a\frac{u}{u+v},
\qquad
Q:a\mapsto ia.
\]

Historical \(L\) shorthand:

> latch the completed entry and open an identity-valued active slot.

This is exact local mathematics.

It is not the complete dual-chart primary-pairing recurrence.

---

### ORTHAD-010B — Modern Orthad L behavior

**Evidence class:** settled structural behavior

During the same \(L\) tick:

- the completed old structure is retained;
- one new active structural direction is appended;
- both chart matrices are extended;
- both directed transfer blocks are extended;
- pair, phase, word, and prior geometry carry;
- no projection occurs.

The exact mixed values, new-new values, and algebraic-rank consequences belong to the primary-pairing construction.

The historical identity-valued active slot is not automatically the complete modern dual-chart \(L\) law.

---

## 7. Current research target and status language

### ORTHAD-011 — Accepted primary-pairing recurrence

**Canonical status statement**

The exact clean primary-pairing recurrence is accepted. Under every selected \(B\), \(Q\), and \(L\) it determines:

- the updated common primary relation;
- both simultaneous counter-oriented chart blocks;
- both following directed transfer blocks;
- the retained structural extension at \(L\).

The accepted construction is the v19–v22 arc:

- v19 establishes the initial relation and first \(B\) (package SHA-256 `4037c8e961631ca4941401438f55d643f30976710d548d41db8e2b86a27b4b4a`);
- corrected v20 establishes the first \(Q\) (package SHA-256 `73fc706f20a5c4a189f7c3ac0b72ef131a8a6f4d72a7c42544096928a6ad30bc`);
- v21 establishes the first \(L\), the hierarchical relation grid, and the post-\(L\) \(B/Q\) transitions (package SHA-256 `f8724e35e531e70f5ea1b178a21ca4850819135dbe5bbcd3952fd86a05bf51ae`);
- the generic multilayer model extends the same recurrence to every finite number of completed layers (bundle SHA-256 `b284e5c0a30fb57b771b14cc85441a11b02ea8466dca752b7c351358eddcf49f`);
- v22 supplies the deep QBL, layer-growth, cardinality, and boundary-grammar oracles at one billion ticks (package SHA-256 `c3f5b81e93cc63766ce720f48b7e7e72cf3074cfbdcac5d07b25d17db740ef6a`).

The recurrence law is defined for every finite prefix. Material verification is finite: exact chart and transfer maps are verified through the accepted finite checkpoints (initial state, first \(B\), first \(Q\), first \(L\), post-\(L\) \(B\), post-\(L\) \(Q\), second \(L\)); the billion-tick record verifies primitive selection, layer growth, and aggregate relation cardinalities only. The billion-tick aggregate runner is not evidence that full chart and transfer maps were materially evolved at that depth. Any implementation claiming depth must exercise the full maps through exact queries and fingerprints, per the accepted validation oracles.

The carrier, seed, chart realization, transfer realization, and \(L\)-block values are accepted subparts of this construction. They are not separate semantic questions about what the Orthad is.

The current upstream research targets are downstream of the accepted recurrence, including the Orthad-to-FQM provenance bridge and the standalone lifted-object engine build governed by the implementation handoff of 2026-07-17.

**Use of “not yet derived”**

An agent may write “not yet recovered or derived” only for one exact formula, map, recurrence, carrier, value, or proof.

It may not use that phrase to reopen a settled rule, and it may not be applied to the accepted primary-pairing recurrence itself.

**Violation examples**

> It is not yet derived whether the Orthad selects the primitive.  
> It is not yet derived whether the two matrices mutate every step.  
> A halt predicate is another missing Orthad law.  
> The primary-pairing recurrence remains an open upstream blocker.

---

## 8. Inspiration and archive boundaries

### ORTHAD-012 — Analogies do not become law

**Canonical rule**

Archives and inspiration papers may recover formulas, expose mechanisms, provide constraints, or correct lost context.

They do not override the active rules.

Yin-Yang overset grids may inform counter-oriented charts and transfer.

Metriplectic \(J/M\) structure may illustrate complementarity without cancellation.

MHD may inform polarity, component transformation, and conservation pressure.

None of these analogies licenses separate primitive operators, inverse primitive action on the second chart, a halt rule, or a new semantic obligation without user ratification.

---

## 9. Internal generativity and derivational closure

### ORTHAD-013

Every component claimed to belong to the retained lifted state must be
constructed autonomously by the internal QBL evolution from:

- the lawful initial primitive state;
- the exact self-selected QBL word;
- the previously retained lifted state.

This requirement includes the Orthad seed, carrier, primary relation, both
chart states, both directed transfer blocks, structural extensions at `L`,
and every cocycle, holonomy, gauge, FQM, or Weil structure claimed to arise
from them.

No external reference, analogy, known mathematical object, target output,
operator bank, candidate search, ranking process, fitting procedure, or
projected observation may supply, select, seed, repair, or alter an internal
component.

External mathematics may identify, describe, constrain, test, or validate a
structure after that structure has been internally generated. Such inspection
remains outside retained recurrence and cannot feed back into it.

Agreement with a known mathematical object establishes identification only.
It does not establish internal derivation.

---

## 10. Required evidence classes

Every load-bearing claim must be marked as one of:

```text
RULE
    Directly licensed by this active rule lock.

CURRENT-CANON RESULT
    Exactly derived or reproduced under the current QBL law.

RECOVERED
    Found in an archive and revalidated against the current rules.

PROVISIONAL
    A proposed mathematical realization or analogy.

CONDITIONAL DOWNSTREAM
    Correct mathematics on supplied downstream objects without a complete
    clean Orthad provenance bridge.
```

A provisional or conditional statement may not be written as settled canon.

---

## 11. Rule-change protocol

No rule changes implicitly.

Use exactly:

```text
[RULE CHANGE PROPOSAL]

Rule ID:
Current exact text:
Proposed exact text:
Reason:
What this newly permits:
What this newly forbids:
Supporting evidence:
Existing claims affected:
```

Until the user explicitly ratifies the patch, the current rule remains active.
