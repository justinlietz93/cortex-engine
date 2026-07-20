
# Corrected First-Q Relational Orthad Derivation

## Exact research question

Starting from the accepted wholly active relational Orthad at \(\Xi_1\), does
the exact internally selected first \(Q\) generate \(\Xi_2\), \(P_2\), both
counter-oriented chart maps, and both directed transfers?

## 1. Why \(P_1\) is wholly active

[CURRENT-CANON RESULT | V20Q002]

The accepted retained prefix is

\[
W_1=B.
\]

Its exact `L` count is zero. Therefore no earlier pairing block has been
latched. The accepted relation

\[
P_1:0\prec_1\frac12\prec_1 1
\]

is the complete active pairing sector at the first \(Q\).

This is the bounded condition under which the whole \(P_1\) relation rotates
by the quarter-turn witness \(i\).

## 2. Exact primitive state update

[CURRENT-CANON RESULT | V20Q001]

At

\[
\Xi_1=(0,(1,2),\theta_0,0,1,B),
\]

the next balanced pair is \((2,3)\), whose product is \(6\), above the current
capacity \(2\). Another phase position remains. The selected primitive is
therefore \(Q\).

The exact state update is

\[
\boxed{
\Xi_2=(0,(1,2),\theta_0+\pi/2,1,2,BQ).
}
\]

The executable state table computes every field, including the symbolic
\(\theta\) residual

\[
\left(\theta_0+\frac{\pi}{2}\right)
-
\left(\theta_0+\frac{\pi}{2}\right)
=0.
\]

## 3. Exact first-Q common relation

[CURRENT-CANON RESULT | V20Q002]

On the wholly active \(P_1\) sector, the settled first-Q action is

\[
F_Q(z)=iz.
\]

The actual incoming determination set and actual incoming edges are
transported:

\[
D_2=F_Q[D_1],
\]

\[
\prec_2=
\left\{
(F_Q(x),F_Q(y)):x\prec_1 y
\right\}.
\]

This statement is bounded to the complete first-Q transition before any `L`.

[CURRENT-CANON RESULT | V20Q003]

Thus

\[
0\mapsto0,\qquad
\frac12\mapsto\frac{i}{2},\qquad
1\mapsto i,
\]

and

\[
\boxed{
P_2:
0\prec_2\frac{i}{2}\prec_2 i.
}
\]

All three actual incoming edges are retained through transport.

## 4. Both chart maps are uniquely forced

[RULE | V20Q013]

The same selected \(Q\) mutates both chart states.

[CURRENT-CANON RESULT | V20Q004]

The plus chart is forced by the commuting equation

\[
\boxed{
\iota_{+,2}\circ F_Q
=
F_Q\circ\iota_{+,1}.
}
\]

Because \(F_Q\) is bijective,

\[
\iota_{+,2}
=
F_Q\circ\iota_{+,1}\circ F_Q^{-1}.
\]

On \(D_2\),

\[
\boxed{\iota_{+,2}(z)=z.}
\]

[CURRENT-CANON RESULT | V20Q005]

The minus chart is independently forced by

\[
\boxed{
\iota_{-,2}\circ F_Q
=
F_Q\circ\iota_{-,1}.
}
\]

Hence

\[
\iota_{-,2}
=
F_Q\circ\iota_{-,1}\circ F_Q^{-1},
\]

and on \(D_2\),

\[
\boxed{\iota_{-,2}(z)=i-z.}
\]

Explicitly,

\[
0\mapsto i,\qquad
\frac{i}{2}\mapsto\frac{i}{2},\qquad
i\mapsto0.
\]

## 5. Both directed transfers

[RULE | V20Q014]

One common relation remains prior to the charts and transfers.

[CURRENT-CANON RESULT | V20Q006]

The transfers are derived from the updated charts:

\[
T_2^{+\to-}
=
\iota_{-,2}\circ\iota_{+,2}^{-1},
\]

\[
T_2^{-\to+}
=
\iota_{+,2}\circ\iota_{-,2}^{-1}.
\]

At this first-Q state both typed directions have the finite action

\[
\boxed{
T_2^{+\to-}(z)=T_2^{-\to+}(z)=i-z.
}
\]

They exchange \(0\) and \(i\), fix \(i/2\), and remain mutual inverses.

[CURRENT-CANON RESULT | V20Q007]

Both naturality squares commute:

\[
F_Q\circ T_1^{+\to-}
=
T_2^{+\to-}\circ F_Q,
\]

\[
F_Q\circ T_1^{-\to+}
=
T_2^{-\to+}\circ F_Q.
\]

The exact mismatch count is zero in both directions.

## 6. What the first Q retains

[CURRENT-CANON RESULT | V20Q008]

The first \(Q\) preserves:

- three determinations;
- three relation edges;
- one structural direction;
- both chart roles;
- both typed transfer directions.

It changes their phase placement and advances the exact state history.

## 7. Controls

[CURRENT-CANON RESULT | V20Q009]

Removing \((0,1)\) from the actual incoming \(P_1\) removes \((0,i)\) from
the output. The lawful and corrupted outputs differ by exactly one edge.

[CURRENT-CANON RESULT | V20Q010]

Leaving the minus chart stale, or applying inverse \(Q\) to it, produces a
nonzero carrier mismatch. Both controls are rejected.

[CURRENT-CANON RESULT | V20Q011]

Primitive \(Q\) is not the chart transfer. \(F_Q\) fails closure on \(D_2\),
while the derived transfer closes and squares to the identity.

## 8. Complete first-Q theorem

[CURRENT-CANON RESULT | V20Q012]

The dependency table is assembled from the computed outputs of V20Q001 through
V20Q011. It contains no literal self-equality or assigned pass token.

Every required dependency passes:

\[
\boxed{
\left(
\widehat{\Xi}_1,\mathcal O(\widehat{\Xi}_1)
\right)
\xrightarrow{Q}
\left(
\widehat{\Xi}_2,\mathcal O(\widehat{\Xi}_2)
\right).
}
\]

The next retained state is exactly

\[
\Xi_2=(0,(1,2),\theta_0+\pi/2,1,2,BQ),
\]

\[
P_2:0\prec_2 i/2\prec_2 i,
\]

\[
\iota_{+,2}(z)=z,\qquad
\iota_{-,2}(z)=i-z,
\]

\[
T_2^{+\to-}(z)=i-z,\qquad
T_2^{-\to+}(z)=i-z.
\]

## 9. Exact remaining obligation

[CURRENT-CANON RESULT]

This package does **not** claim

\[
P_{t+1}=F_{Q*}P_t
\]

as a whole-retained-object formula after one or more `L` steps.

After `L`, old completed pairing blocks must remain latched while \(Q\)
rotates only the active pairing data. The mixed old-new, new-old, and new-new
recurrence remains open.

No post-`L`, Branch 1, or CF bridge investigation is begun here.
