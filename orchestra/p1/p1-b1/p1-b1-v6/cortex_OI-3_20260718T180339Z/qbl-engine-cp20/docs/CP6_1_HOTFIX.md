# CP6.1 Hotfix: Allocation Slack Is Not Retained State

## Defect

`OwnedOrthadState` derived `PartialEq` and `Eq`. The derived comparison included the
entire backing `Vec<QblOrthadAxisU128>`, including zeroed spare capacity slots that
are not part of the authoritative Orthad state.

A state restored from a canonical snapshot allocates exactly `axis_count` axes. A
live state may reserve additional unused slots. The two representations therefore
compared unequal despite carrying identical custody coordinates and identical
retained axes.

## Correction

State equality now compares only:

- `u`, `v`;
- domain and local position;
- quarter-turn count;
- authoritative `axis_count`;
- the first `axis_count` retained axes.

Backing-buffer capacity and unused slots are excluded.

## Regression

`spare_axis_capacity_is_not_authoritative_state` compares:

- an overprovisioned two-axis state with eight allocated slots; and
- its compact snapshot-restored form with two allocated slots.

The states must compare equal while their allocation capacities remain different.
