# First `L`: retained hierarchy and the exact four-component relation grid

## Exact research question

Does the first internally selected `L`, starting from the accepted relational Orthad at

\[
\Xi_2=(0,(1,2),\theta_0+\pi/2,1,2,BQ),
\]

generate an exact retained old layer, one new active layer, the complete old-old/old-new/new-old/new-new relation data, both chart readings, both directed transfers, and a bounded post-`L` `B/Q` recurrence?

## Result

[CURRENT-CANON RESULT | V21L013]

Yes. The first `L` is complete at the finite typed relation-grid level. The result does not choose a matrix, scalar mixed weight, normalization, projector, or downstream carrier.

The construction also gives the first two post-`L` ticks:

\[
L\;B\;Q.
\]

The old layer is recovered exactly after both active updates.

---

# Part I. Finish Domain 0 from the accepted state

## 1. Exact primitive path from \(\Xi_2\)

[CURRENT-CANON RESULT | V21L001]

At every tick, primitive selection is recomputed from the actual state under `B>Q>L`.

| Step | Before pair | `k` | `j` | Capacity | `B` test | Selected | After pair | Word |
|---:|---:|---:|---:|---:|---|:---:|---:|---|
| 3 | `(1,2)` | 1 | 2 | 4 | next `(2,3)`, product 6 > 4 | `Q` | `(1,2)` | `BQQ` |
| 4 | `(1,2)` | 2 | 3 | 64 | next product 6 <= 64 | `B` | `(2,3)` | `BQQB` |
| 5 | `(2,3)` | 2 | 3 | 64 | next product 15 <= 64 | `B` | `(3,5)` | `BQQBB` |
| 6 | `(3,5)` | 2 | 3 | 64 | next product 40 <= 64 | `B` | `(5,8)` | `BQQBBB` |
| 7 | `(5,8)` | 2 | 3 | 64 | next product 104 > 64 | `Q` | `(5,8)` | `BQQBBBQ` |
| 8 | `(5,8)` | 3 | 4 | 256 | next product 104 <= 256 | `B` | `(8,13)` | `BQQBBBQB` |
| 9 | `(8,13)` | 3 | 4 | 256 | next product 273 > 256 | `Q` | `(8,13)` | `BQQBBBQBQ` |
| 10 | `(8,13)` | 4 | 5 | 1024 | next product 273 <= 1024 | `B` | `(13,21)` | `BQQBBBQBQB` |
| 11 | `(13,21)` | 4 | 5 | 1024 | next product 714 <= 1024 | `B` | `(21,34)` | `BQQBBBQBQBB` |
| 12 | `(21,34)` | 4 | 5 | 1024 | next product 1870 > 1024 | `Q` | `(21,34)` | `BQQBBBQBQBBQ` |
| 13 | `(21,34)` | 5 | 6 | 4096 | final position; current product 714 < 4096 | `B` | `(34,55)` | `BQQBBBQBQBBQB` |
| 14 | `(34,55)` | 5 | 6 | 4096 | final position; current product 1870 < 4096 | `B` | `(55,89)` | `BQQBBBQBQBBQBB` |
| 15 | `(55,89)` | 5 | 6 | 4096 | current product 4895 >= 4096; `Q` also blocked | `L` | `(55,89)` | `BQQBBBQBQBBQBBL` |

The retained state after `L` is

\[
\boxed{
\Xi_L=(1,(55,89),\theta_0+5\pi/2,0,7,BQQBBBQBQBBQBBL).
}
\]

`L` adds no quarter turn.

## 2. The repeated pre-`L` `Q` law

[CURRENT-CANON RESULT | V21L002]

No `L` occurs anywhere before Step 15. Therefore the complete current finite pointed relation remains the active sector at every earlier `Q`.

The already accepted first-`Q` recurrence repeats without a new assumption:

\[
F_Q(z)=iz,
\]

\[
D' = F_Q[D],
\qquad
\prec' = \{(F_Q(x),F_Q(y)):x\prec y\},
\]

\[
\iota_\pm'\circ F_Q=F_Q\circ\iota_\pm,
\]

\[
T'^{\pm\to\mp}\circ F_Q=F_Q\circ T^{\pm\to\mp}.
\]

The law reads and transports every actual incoming point, edge, chart map, and transfer map.

## 3. The intrinsic pre-`L` `B` law

[CURRENT-CANON RESULT | V21L003]

Let an actual active pointed chain be

\[
0\prec a\prec x_2\prec\cdots\prec x_m,
\]

where \(a\) is the retained first successor of zero. For the selected `B` at pair \((u,v)\), define

\[
\lambda_B=\frac{u}{u+v},
\qquad
0<\lambda_B<1,
\]

and

\[
\boxed{a'=\lambda_B a.}
\]

Because \(a'\) lies on the same phase ray strictly between \(0\) and \(a\), the exact intrinsic relation update is

\[
D'=D\cup\{a'\},
\]

\[
\prec'=
\prec
\cup\{(0,a')\}
\cup\{(a',x):x\in D\setminus\{0\}\}.
\]

This is the general form of the accepted first-`B` betweenness extension. It retains every actual incoming point and edge. It does not regenerate a preferred chain from the pair metadata.

The chart maps extend uniquely by the new position in the plus and reverse readings. The transfers remain their change-of-reading composites.

## 4. Exact completed Domain-0 relation

[CURRENT-CANON RESULT | V21L004]

Applying the actual `Q/B` sequence gives the completed relation

\[
\boxed{
0
\prec \frac{i}{4895}
\prec \frac{i}{1870}
\prec \frac{i}{714}
\prec \frac{i}{273}
\prec \frac{i}{104}
\prec \frac{i}{40}
\prec \frac{i}{15}
\prec \frac{i}{6}
\prec \frac{i}{2}
\prec i.
}
\]

It contains eleven determinations and

\[
\binom{11}{2}=55
\]

retained strict relation edges.

The plus chart reads the displayed order. The minus chart reads its reversal. The middle determination \(i/104\) is fixed by the order-reversal transfer; the other five pairs exchange.

Both typed transfers remain mutual inverses and order two.

---

# Part II. What the first `L` generates

## 5. The new active axis is internally seeded

[CURRENT-CANON RESULT | V21L005]

The new axis is not a supplied carrier or an identity matrix entry.

The derivation is:

1. `L` is internally selected only after the old active domain saturates.
2. ORTHAD-010B and the active QBL `L` law retain the complete old object and open exactly one new unmutated direction.
3. CF000 says the new axis inherits the primitive unresolved opposition and immediately bears its own axis-proper effective invariant.
4. The accepted v19 relation theorem says an unrefined pole-bearing axis has the minimal pointed relation

\[
P_{\mathrm{seed}}=(\{0,1\},\{(0,1)\};0,1).
\]

Therefore the internally opened active relation is

\[
\boxed{P_{\mathrm{new}}:0_{\mathrm n}\prec 1_{\mathrm n}.}
\]

The axis tag records architectural role. It is not a second primitive origin.

## 6. The complete four-component primary relation

[CURRENT-CANON RESULT | V21L006]

The first `L` extends each ordered argument architecture into old and new sectors. CF000's numerical relation grid and ordered-pair algebra require every currently realizable cross-axis placement to remain available.

Let \(D_{\mathrm o}\) be the eleven-point completed old set and

\[
D_{\mathrm n}=\{0_{\mathrm n},1_{\mathrm n}\}.
\]

The post-`L` primary object is the typed four-component relation grid

\[
\boxed{
P_L=
\left(
P_{\mathrm{oo}},
P_{\mathrm{on}},
P_{\mathrm{no}},
P_{\mathrm{nn}}
\right).
}
\]

Its components are

\[
\boxed{P_{\mathrm{oo}}=\operatorname{Emb}_{\mathrm o}(P_{\mathrm{old}}),}
\]

\[
\boxed{P_{\mathrm{on}}=D_{\mathrm o}\times D_{\mathrm n},}
\]

\[
\boxed{P_{\mathrm{no}}=D_{\mathrm n}\times D_{\mathrm o},}
\]

\[
\boxed{P_{\mathrm{nn}}=\{(0_{\mathrm n},1_{\mathrm n})\}.}
\]

The exact finite sizes are

```text
old-old: 55
old-new: 22
new-old: 22
new-new: 1
```

The mixed blocks are **typed ordered placements**. No scalar coefficient, inner product, matrix entry, zero law, or normalization is assigned.

This distinction closes the earlier false choice between unsupported zero mixed blocks and unsupported numerical mixed values. The exact source-generated content at first admission is the complete placement relation itself.

## 7. Both chart readings

[CURRENT-CANON RESULT | V21L007]

On each axis, the plus reading preserves the pointed order and the minus reading reverses it.

Write

\[
r_{\mathrm o}:D_{\mathrm o}\to D_{\mathrm o},
\qquad
r_{\mathrm n}:D_{\mathrm n}\to D_{\mathrm n}
\]

for the two order reversals.

The plus chart acts componentwise by the identity. The minus chart acts componentwise by \(r_{\mathrm o}\) and \(r_{\mathrm n}\):

\[
\Omega^-_{\mathrm{on}}
=
\{(r_{\mathrm o}(x),r_{\mathrm n}(y)):(x,y)\in P_{\mathrm{on}}\},
\]

with the analogous formulas for `oo`, `no`, and `nn`.

This componentwise extension is unique among maps that commute with both coordinate projections and agree with the already-derived factor chart maps.

The plus and minus chart blocks have the same four exact component sizes as \(P_L\).

## 8. Both directed transfers

[CURRENT-CANON RESULT | V21L008]

The directed transfers remain derived from the two chart readings:

\[
T_L^{+\to-}=\iota_{-,L}\circ\iota_{+,L}^{-1},
\]

\[
T_L^{-\to+}=\iota_{+,L}\circ\iota_{-,L}^{-1}.
\]

On the old sector they apply \(r_{\mathrm o}\). On the active sector they apply \(r_{\mathrm n}\). On mixed placements they apply the corresponding reversal to each typed coordinate.

The exact finite checks give

\[
(T_L^{+\to-}\circ T_L^{-\to+})=\operatorname{id},
\]

and zero block-naturality residual.

## 9. Exact embedding and recovery

[CURRENT-CANON RESULT | V21L009]

The old-point embedding is

\[
\operatorname{Emb}_{\mathrm o}(x)=(\mathrm{old},x).
\]

The old-relation embedding is

\[
\operatorname{Emb}_{\mathrm o}^{P}(x,y)
=((\mathrm{old},x),(\mathrm{old},y)).
\]

Recovery selects the old sector and removes the role tag:

\[
\operatorname{Rec}_{\mathrm o}(\mathrm{old},x)=x.
\]

Therefore

\[
\boxed{
\operatorname{Rec}_{\mathrm o}\circ\operatorname{Emb}_{\mathrm o}
=\operatorname{id}_{D_{\mathrm o}}.
}
\]

At the relation, chart, and transfer levels:

\[
\boxed{
\operatorname{Rec}_{\mathrm o}^{P}(P_{\mathrm{oo}})
=P_{\mathrm{old}},
}
\]

\[
\boxed{
\operatorname{Rec}_{\mathrm o}\circ\iota_{\pm,L}\circ
\operatorname{Emb}_{\mathrm o}
=\iota_{\pm,\mathrm{old}},
}
\]

\[
\boxed{
\operatorname{Rec}_{\mathrm o}\circ T_L^{\pm\to\mp}\circ
\operatorname{Emb}_{\mathrm o}
=T_{\mathrm{old}}^{\pm\to\mp}.
}
\]

Every computed residual is zero.

---

# Part III. The first post-`L` `B/Q` recurrence

## 10. First new-domain `B`

[CURRENT-CANON RESULT | V21L010]

Immediately after `L`,

\[
q=(55,89),
\qquad
j=7,
\qquad
\Delta(7)=16384.
\]

The next pair is

\[
(89,144),
\qquad
89\cdot144=12816<16384,
\]

so `B` is internally selected.

The old sector is the identity branch of the update. On the active sector,

\[
a=1,
\qquad
\lambda_B=\frac{55}{144},
\]

so

\[
\boxed{
P_{\mathrm n}^{(B)}:
0_{\mathrm n}\prec\frac{55}{144}\prec1_{\mathrm n}.
}
\]

The mixed blocks update by the changed active carrier:

\[
P_{\mathrm{on}}^{(B)}=D_{\mathrm o}\times D_{\mathrm n}^{(B)},
\]

\[
P_{\mathrm{no}}^{(B)}=D_{\mathrm n}^{(B)}\times D_{\mathrm o}.
\]

Their sizes become 33 and 33. The old-old block remains the same 55-edge object.

## 11. First new-domain `Q`

[CURRENT-CANON RESULT | V21L011]

After that `B`, the next child would be \((144,233)\), with product

\[
144\cdot233=33552>16384.
\]

Since the new domain still has available phase positions, the next primitive is `Q`.

The old layer remains fixed. The active layer transports by \(F_Q(z)=iz\):

\[
\boxed{
P_{\mathrm n}^{(BQ)}:
0_{\mathrm n}
\prec i\frac{55}{144}
\prec i_{\mathrm n}.
}
\]

The exact post-`L` `Q` component law at this first layer is

\[
P_{\mathrm{oo}}' = P_{\mathrm{oo}},
\]

\[
P_{\mathrm{on}}'=(\operatorname{id}_{\mathrm o}\times F_Q)
[P_{\mathrm{on}}],
\]

\[
P_{\mathrm{no}}'=(F_Q\times\operatorname{id}_{\mathrm o})
[P_{\mathrm{no}}],
\]

\[
P_{\mathrm{nn}}'=(F_Q\times F_Q)[P_{\mathrm{nn}}].
\]

Both charts and both transfers update by the same factorwise rule. Recovery of the old layer remains exact.

This is not the rejected whole-object rotation. It is the source-required active-only quarter turn with exact old-layer retention.

## 12. Finite discrete conservation identity

[CURRENT-CANON RESULT | V21L015]

Let \(E_B\) and \(E_Q\) be the two post-`L` updates above. Then

\[
\boxed{
\operatorname{Rec}_{\mathrm o}\circ E_B\circ
\operatorname{Emb}_{\mathrm o}
=\operatorname{id}_{\mathrm o},
}
\]

\[
\boxed{
\operatorname{Rec}_{\mathrm o}\circ E_Q\circ
\operatorname{Emb}_{\mathrm o}
=\operatorname{id}_{\mathrm o}.
}
\]

The identities hold for the old points, all 55 old relation edges, the old plus/minus charts, and both old directed transfers.

The measured difference across `after L`, `after B`, and `after Q` is zero.

---

# Part IV. Controls

## 13. Required negative controls

[CURRENT-CANON RESULT | V21L012]

### Corrupted-old control

Deleting a retained old determination changes the recovered old relation. The difference is nonzero; the implementation does not reconstruct the canonical old layer from primitive metadata.

### Missing-mixed control

Deleting one old-new placement produces an exact mixed-block residual of one. The incomplete grid is rejected.

### Wrong-old-`Q` control

Applying the quarter turn to the old latched layer creates a nonzero old-recovery residual. The update is rejected.

### Prior-state control

Two lawful active chains with the same primitive pair but different actual incoming active determinations produce different `B` outputs. The recurrence depends on the actual retained state.

### Transfer controls

All lawful transfer squares and block-naturality diagrams have zero residual. Split or stale chart actions do not.

---

# Part V. Downstream comparisons after internal generation

## 14. CF03 hierarchy

[CONDITIONAL DOWNSTREAM | V21L014]

The internally generated finite hierarchy has one retained layer at `A=0`, and each `L` adds one layer. Thus the discrete layer count is

\[
h_A=A+1.
\]

The QBL phase-position count is

\[
N_A=6\cdot2^A.
\]

Therefore

\[
\boxed{
h_A=1+\log_2\frac{N_A}{N_0}.
}
\]

For `A=0,...,5`, the exact residual is zero.

Under the declared downstream identification

\[
\frac{N_A}{N_0}\longleftrightarrow\frac{L}{\ell_0},
\]

this is an exact discrete projection matching the CF03 logarithmic hierarchy form. The scale identification remains a downstream condition; it does not generate the relation grid.

## 15. CF15 and CF14

[CONDITIONAL DOWNSTREAM | V21L016]

The old-layer readout has exact discrete difference zero under the first active `B/Q` pair. This supplies the finite ancestor required by the CF15 descent theorem:

\[
\operatorname{Diff}(Q\circ\Pi_{\mathrm{Noether}})=0.
\]

A Noether identification still requires a lawful zero-cost symmetry projector and charge interpretation. Those are not inserted into retained recurrence.

[CURRENT-CANON RESULT | V21L017]

The first-`L` object does not generate an endpoint-fixed path or articulation-cost density. Therefore the CF14 action projector cannot be instantiated from this finite state alone. The failure is specific to that projection and does not weaken the discrete preservation theorem.

## 16. Branch 1 follower pair

[CONDITIONAL DOWNSTREAM | V21L018]

The supplied Branch 1 result provides two ordered half-open follower regions and an oriented handoff. The exact QBL boundary-orbit semiconjugacy provides a custody-based readout at completed domain boundaries.

The current maps support this classification:

```text
literal chart identity: rejected
chart-support identity: not established
custody-mediated boundary readout: supported
recurrence constraint from ordered handoff: supported
Orthad-only follower map: not established
```

The strongest surviving statement is therefore:

> Branch 1 is a custody-mediated boundary readout and a constraint on future chart/transfer recurrence, not the literal finite Orthad chart state or its support.

## 17. CF18 and CF19

[CONDITIONAL DOWNSTREAM | V21L019]

Let \(\Pi_{\mathrm{active}}\) forget the old layer and retain only the current active layer. This projection is non-injective: different complete states can share the same active layer while carrying different old histories.

The omitted old object is therefore exact hidden-return burden under the active-only projection. This supplies a finite constraint for a later CF18 scale re-articulation law. It does not derive \(\beta_i(\mu)\).

[RECOVERED | V21L020]

CF19 remains historical pre-Orthad provenance. No CF19 carrier, matrix, seed, or recurrence value is used here.

---

# Complete first-`L` transition

[CURRENT-CANON RESULT | V21L013]

\[
\boxed{
\left(
\widehat\Xi_{14},
P_{14},
\Omega_{14}^+,
\Omega_{14}^-,
T_{14}^{+\to-},
T_{14}^{-\to+}
\right)
\xrightarrow{L}
\left(
\widehat\Xi_L,
P_L,
\Omega_L^+,
\Omega_L^-,
T_L^{+\to-},
T_L^{-\to+}
\right).
}
\]

The next state contains:

1. the exact 11-point completed old relation and all 55 edges;
2. the exact new pointed relation `0_new<1_new`;
3. all 22 old-new placements;
4. all 22 new-old placements;
5. both componentwise chart readings;
6. both componentwise directed transfers;
7. exact old embedding and recovery;
8. the complete word, pair, phase, and primitive history.

The immediately following recurrence is

\[
\boxed{
P_L\xrightarrow{B}P_{LB}\xrightarrow{Q}P_{LBQ},
}
\]

with exact old-layer conservation.

This is a nontrivial positive internally generated result. It supplies the first retained hierarchical extension and the first bounded post-`L` `B/Q` law for the next interaction.

## Exact remaining scope

[CURRENT-CANON RESULT]

A second or later `L`, and a closed all-depth formula for arbitrary nested layers, are not claimed in this package.
