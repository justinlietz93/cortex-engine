# Executable Orthad Contract

## 1. Primitive state

Use the intended notation

\[
\Xi_t=(A_t,q_t,\theta_t,k_t,j_t,W_t),
\qquad q_t=(u_t,v_t).
\]

`Xi` alone selects one primitive under the strict priority

\[
B>Q>L.
\]

The Orthad never selects, permits, blocks, or changes that primitive.

## 2. Retained lifted state

A faithful implementation retains enough exact state to reconstruct

\[
\widehat{\Xi}_t=
\left(
\Xi_t,
P_t,
\Omega_t^+,
\Omega_t^-,
T_t^{+\to-},
T_t^{-\to+}
\right).
\]

The accepted executable representation is an ordered tuple of completed axis relations plus one active axis relation:

```text
completed = (D_0, D_1, ..., D_{A-1})
active    = D_A
```

`P`, both charts, and both transfers are first-class exact views generated from this retained hierarchy. They may be stored explicitly or reconstructed from exact retained descriptors. They may not be replaced by cardinality counters.

## 3. Axis relation

Each axis is an ordered finite tuple

```text
D = (x_0, x_1, ..., x_{n-1})
```

with `x_0 = 0` and no duplicate points.

Its intrinsic strict relation is

\[
E(D)=\{(x_r,x_s):r<s\}.
\]

The active determination is `x_1`.

## 4. Initial state

The initial axis is

\[
D_0=(0,1).
\]

The initial primary relation is the strict edge

\[
0\prec1.
\]

The plus chart is identity. The minus chart reverses the ordered axis. Both directed transfers are the corresponding chart change.

## 5. `B` update

For current pair `q=(u,v)`, set

\[
f_B=\frac{u}{u+v}.
\]

Let the active axis be

\[
D=(0,a,x_2,\ldots,x_{n-1}).
\]

The Orthad `B` update is

\[
D\mapsto(0,f_Ba,a,x_2,\ldots,x_{n-1}).
\]

Only the active layer changes. Every completed layer remains byte-for-byte and mathematically unchanged.

The primitive pair advances independently by the exact QBL rule

\[
(u,v)\mapsto(v,u+v).
\]

## 6. `Q` update

The quarter-turn witness is multiplication by `i`.

For the active axis

\[
D=(x_0,\ldots,x_{n-1}),
\]

set

\[
D\mapsto iD=(ix_0,\ldots,ix_{n-1}).
\]

Only the active layer changes. Every completed layer remains unchanged.

The primitive state advances phase and phase-position exactly as specified by the QBL law.

## 7. `L` update

When `L` is selected:

```text
completed := completed + (active,)
active    := (0,1)
```

The completed old structure is retained exactly. One new active structural direction opens. Pair, phase, word, and all prior geometry carry. `L` adds no quarter turn.

## 8. Primary relation across layers

For every layer `D_r`, the diagonal block is its intrinsic strict relation `E(D_r)`.

For distinct layers `D_r` and `D_s`, the mixed block is the full directed Cartesian placement

\[
D_r\times D_s.
\]

Both directions are represented:

\[
D_r\times D_s,
\qquad
D_s\times D_r.
\]

A missing mixed pair would omit a lawful cross-axis placement from a relation grid claimed complete. No internal selector exists that could choose a proper subset.

## 9. Charts

On each layer `D=(x_0,\ldots,x_{n-1})`:

```text
plus(x_r)  = x_r
minus(x_r) = x_(n-1-r)
```

The charts act factorwise on every primary-relation block.

The same selected primitive mutates both chart presentations in the same atomic tick. Counter-orientation belongs to the chart states, not to a split or inverse primitive.

## 10. Directed transfers

The typed transfers are generated from the charts:

\[
T^{+\to-}=\iota_-\circ\iota_+^{-1},
\qquad
T^{-\to+}=\iota_+\circ\iota_-^{-1}.
\]

In the accepted reversal realization, both point maps are the axis reversal, while their source and target types remain distinct.

They act factorwise on mixed relation blocks.

The two transfers are mutual inverses. In this realization each is also an involution.

## 11. Atomic tick

Every tick has this order:

```text
1. Xi selects one primitive U in {B,Q,L}.
2. Xi advances under U.
3. The same U updates the retained layer hierarchy and common relation.
4. Both counter-oriented charts update from that relation.
5. Both typed directed transfers update or retain inside the same tick.
6. The complete lifted state is retained.
7. Only then may the next primitive be selected.
```

No projection or external target comparison occurs inside this recurrence.

## 12. Required queries

The engine must answer exactly:

```text
primitive state
completed-layer count
active layer
point count for any layer
exact point at any layer/index
same-layer relation membership
cross-layer relation membership
plus-chart image
minus-chart image
plus-to-minus transfer image
minus-to-plus transfer image
full-state fingerprint
snapshot and restore
```

The implementation may use a compact exact representation. Every result above must remain reconstructible without enumerating the entire relation grid.
