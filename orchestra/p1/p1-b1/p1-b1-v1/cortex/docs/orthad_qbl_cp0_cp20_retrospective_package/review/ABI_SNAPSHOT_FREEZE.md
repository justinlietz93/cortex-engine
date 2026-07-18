# ABI and snapshot freeze recommendation

## Freeze now

### Primitive semantic contract

Freeze the accepted behavior of autonomous priority `B > Q > L`, one primitive per admitted step, failure atomicity, and disposable primitive receipt.

### Local-cell snapshot v1 read compatibility

Freeze the canonical little-endian `phase_cell_snapshot_v1` byte layout and decoder behavior. It has:

- an explicit version;
- native/Rust byte-exact fixture agreement;
- checksum and independent structural validation;
- every-byte corruption tests;
- truncation tests;
- failure atomicity;
- destroy/load/continue equivalence.

Future schema changes should write a new version while retaining v1 decoding.

## Do not freeze yet

### All v0 in-memory C structs

Effects, completions, routes, graphs, claims, and several world structures are fixed-capacity implementation types, not durable wire formats. They lack a uniform ABI version negotiation policy and are still likely to be consolidated.

### Complete binary ABI label

`QBL_ABI_VERSION_V0` currently carries value `0x00010004`. Before declaring ABI v1, perform a dedicated symbol, calling-convention, reserved-field, enum-extension, and platform-layout review. Rename the version constant so the identifier and encoded version communicate the same policy.

## Required pre-freeze evidence

- layout tests on at least two compilers and two optimization modes;
- explicit little-endian policy and unsupported-endian failure behavior;
- symbol allowlist and visibility check;
- backward decoder tests using archived fixtures;
- forward-compatibility rules for reserved fields and enum values;
- one non-x86 reference implementation or an explicit x86-64-only contract.
