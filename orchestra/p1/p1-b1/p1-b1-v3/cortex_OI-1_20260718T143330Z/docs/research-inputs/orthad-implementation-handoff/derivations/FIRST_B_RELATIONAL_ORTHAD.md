
# Complete First-B Relational Orthad Transition

## Prior component

\[
X_0=(0,(1,1),\theta_0,0,1,\varepsilon).
\]

\[
P_0=(\{0,1\},\{(0,1)\};0,1).
\]

The chart maps are

\[
\iota_{+,0}:0\mapsto0,\ 1\mapsto1,
\]

\[
\iota_{-,0}:0\mapsto1,\ 1\mapsto0.
\]

The directed transfers are

\[
T_0^{+\to-}
=
\iota_{-,0}\circ\iota_{+,0}^{-1},
\]

\[
T_0^{-\to+}
=
\iota_{+,0}\circ\iota_{-,0}^{-1}.
\]

## Selected primitive

\[
B:(1,1)\mapsto(1,2).
\]

## Update law

The new determination is

\[
m=\frac{0+1}{1+1}=\frac12.
\]

The common relation updates intrinsically:

\[
D_1=D_0\cup\{m\},
\]

\[
\prec_1=\prec_0\cup\{(0,m),(m,1)\}.
\]

The chart maps extend uniquely by endpoint orientation and betweenness.

The transfers remain chart-change composites.

## Next component

\[
X_1=(0,(1,2),\theta_0,0,1,B).
\]

\[
P_1=
\left(
\left\{0,\frac12,1\right\},
\left\{
\left(0,\frac12\right),
\left(\frac12,1\right),
(0,1)
\right\};
0,1
\right).
\]

\[
\iota_{+,1}:
0\mapsto0,\quad
\frac12\mapsto\frac12,\quad
1\mapsto1.
\]

\[
\iota_{-,1}:
0\mapsto1,\quad
\frac12\mapsto\frac12,\quad
1\mapsto0.
\]

\[
T_1^{+\to-}:
0\mapsto1,\quad
\frac12\mapsto\frac12,\quad
1\mapsto0.
\]

\[
T_1^{-\to+}:
0\mapsto1,\quad
\frac12\mapsto\frac12,\quad
1\mapsto0.
\]

## Canonical incidence presentations after derivation

These matrices are displays of the already-derived finite relations. They
are not the source of the construction.

For the ordered labels `0,1`:

\[
\Omega_0^+
=
\begin{pmatrix}
0&1\\
0&0
\end{pmatrix},
\qquad
\Omega_0^-
=
\begin{pmatrix}
0&0\\
1&0
\end{pmatrix}.
\]

For the ordered labels `0,1/2,1`:

\[
\Omega_1^+
=
\begin{pmatrix}
0&1&1\\
0&0&1\\
0&0&0
\end{pmatrix},
\qquad
\Omega_1^-
=
\begin{pmatrix}
0&0&0\\
1&0&0\\
1&1&0
\end{pmatrix}.
\]

The transfer presentations are the permutation matrices induced by the
derived change-of-reading maps.
