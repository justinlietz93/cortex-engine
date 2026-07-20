# CP6.1 Hotfix Report

## Trigger

The Acer target passed all native CP0–CP6 tests, sanitizers, snapshot CLI save,
inspection, and wordless resume. One Rust test failed:

```text
qbl_persistence::tests::atomic_file_replace_and_process_style_resume
```

The left and right values had identical custody coordinates, `axis_count`, and
retained axes. They differed only in the number of unused zeroed slots in the
backing axis vector.

## Root cause

`OwnedOrthadState` derived `PartialEq` and `Eq`, causing allocator provisioning to
be compared as if it were retained Orthad state.

## Correction

Custom equality now compares the authoritative prefix only. Spare buffer capacity
is excluded.

## Added regression

```text
spare_axis_capacity_is_not_authoritative_state
```

The regression compares an eight-slot in-memory state with a two-slot canonical
snapshot restoration. Both have `axis_count=2` and must compare equal.

## Validation in packaging environment

- `make check`: PASS
- `make sanitizer`: PASS
- Rust compilation: NOT RUN because Cargo is unavailable in the packaging host

The Acer must run `cargo test --workspace` to close the hotfix.
