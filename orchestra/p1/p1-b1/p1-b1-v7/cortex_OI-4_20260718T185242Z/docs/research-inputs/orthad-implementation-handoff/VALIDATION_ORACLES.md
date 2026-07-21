# Validation Oracles

## Finite exact oracles

Use these as tick-by-tick mathematical oracles:

- `reference_code/first_b_relational_orthad.py`
- `reference_code/first_q_relational_orthad.py`
- `reference_code/first_l_hierarchical_relation_grid.py`
- `reference_code/orthad_multilayer_exact.py`
- `reference_code/orthad_multilayer_execution.py`

Required checkpoints:

```text
initial state
first B
first Q
first L
first post-L B
first post-L Q
second L
```

At every checked prefix compare:

```text
Xi coordinates
ordered layer sizes
exact layer points
same-layer relations
mixed-block membership
plus-chart images
minus-chart images
both transfer images
old-layer preservation
full-state fingerprint
```

## Deep execution oracle

The v22 package supplies an exact QBL and layer-growth oracle:

```text
total ticks: 1,000,000,000
B:             590,234,483
Q:             409,765,491
L:                      26
final A:                26
final k:         7,112,339
final j:       409,765,518
```

It also supplies all `L` checkpoints, layer sizes, aggregate relation cardinalities, the first 10,000-tick slow/fast cross-check, and the 10,000-boundary carry word.

Use v22 to validate primitive selection, layer growth, and aggregate cardinalities.

Do not treat its billion-tick native aggregate runner as evidence that full chart maps and transfer maps were materially evolved at one billion ticks. The full maps are defined by the accepted recurrence and must be exercised by the new engine through exact queries and fingerprints.

## Required negative controls

The engine must reject or detect at least:

```text
missing a lawful mixed Cartesian placement
mutating a completed layer during later B or Q
using a stale or inverse primitive on the minus chart
swapping the two typed transfer directions
corrupting a retained layer descriptor
corrupting a snapshot
restoring into state after a failed validation
```

## Long-run acceptance

A long run passes only when:

```text
QBL checkpoint mismatch count = 0
layer-size mismatch count = 0
old-layer mutation residual = 0
chart consistency residual = 0
transfer inverse residual = 0
snapshot round-trip residual = 0
replay continuation residual = 0
```
