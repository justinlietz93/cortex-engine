# Gravity Kernel Scope Correction

Timestamp: `20260721T094905Z`

## Exact correction

There is no gravity-specific assembly routine in the Cortex Engine kernel.

`qbl_step_wide_v0.S` is the compiled wide arithmetic implementation of the autonomous `B/Q/L` step law. It chooses and applies `B`, `Q`, or `L` from the current `u`, `v`, domain, local position, quarter-turn count, and capacity law.

The gravity observatory linked this kernel to guarantee that the recorded primitive and product history came from the accepted autonomous recurrence.

The following calculation occurred in the observer and analysis layer:

- record `uv` after generated transitions;
- count `B` events between generated `Q` closures;
- compute `w=log(uv)`;
- calculate the centered multiplicative defect;
- compare the result with the CF12 gravity criterion.

## Correct authority scope

Accepted engine output:

- first gravity-capable geometry at `L15`;
- first electromagnetic light cell at `Q17`;
- first post-light closure-cadence change at `Q22`;
- exact `u`, `v`, and product receipts.

Accepted exact external readout:

- the `Q22` factor `10233665/3908808`;
- mature scalar timing defects approaching `±2 log(phi)`.

Active native extraction:

- recover the matching nonuniform plaquette/transport defect from the generated Orthad primary relation, dual charts, cross-layer relations, and directed transfers.

The scalar readout validates the native relational result after that extraction. It does not replace it.
