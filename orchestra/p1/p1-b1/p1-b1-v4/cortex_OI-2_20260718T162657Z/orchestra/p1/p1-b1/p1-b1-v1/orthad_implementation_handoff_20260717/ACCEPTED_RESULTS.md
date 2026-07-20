# Accepted Results to Preserve

## Initial relation and first `B`

\[
P_0=(\{0,1\},\{(0,1)\};0,1).
\]

After the first `B`:

\[
D_1=(0,\tfrac12,1),
\]

with all strict-order edges

\[
(0,\tfrac12),\quad(\tfrac12,1),\quad(0,1).
\]

The plus chart is identity. The minus chart swaps the endpoints and fixes `1/2`. Both directed transfers are that chart change.

## First `Q`

The next selected primitive after the first `B` is `Q`.

\[
D_2=(0,\tfrac{i}{2},i).
\]

The strict relation, both charts, and both transfers are the exact `i`-pushforward of the first-`B` state.

## First completed domain

The exact first-domain word is

```text
BQQBBBQBQBBQBBL
```

The completed Domain-0 axis is

\[
0 < \frac{i}{4895} < \frac{i}{1870} < \frac{i}{714}
< \frac{i}{273} < \frac{i}{104} < \frac{i}{40}
< \frac{i}{15} < \frac{i}{6} < \frac{i}{2} < i.
\]

After the first `L`, the new active axis is

\[
0_n<1_n.
\]

The first hierarchical block counts are:

```text
old-old: 55
old-new: 22
new-old: 22
new-new: 1
```

## First post-`L` `B`

The primitive pair advances

\[
(55,89)\mapsto(89,144).
\]

The new active determination is

\[
\frac{55}{144},
\]

so the active axis is

\[
0_n<\frac{55}{144}<1_n.
\]

The completed Domain-0 layer remains unchanged.

## First post-`L` `Q`

The active axis becomes

\[
0_n<i\frac{55}{144}<i_n.
\]

The completed Domain-0 layer remains unchanged.

## Generic finite-layer recurrence

For every finite number of `L` events:

```text
B updates only the active layer.
Q updates only the active layer.
L appends the active layer to the ordered completed tuple and opens (0,1).
```

The common relation contains each layer's strict-order block and every directed cross-layer Cartesian block.

The plus chart is factorwise identity. The minus chart is factorwise reversal. Both directed transfers are generated from those charts.

## Exact relation cardinality

For layer sizes `n_0,...,n_A`, let

\[
N=\sum_r n_r.
\]

Then

\[
\text{within} = \sum_r \frac{n_r(n_r-1)}2,
\]

\[
\text{directed cross} = N^2-\sum_r n_r^2,
\]

\[
\text{total primary-relation entries}
=\text{within}+\text{directed cross}.
\]

These formulas are validation consequences of the exact structural recurrence. They are not a substitute for chart and transfer behavior.
