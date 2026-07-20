# Wordless snapshot contract

## Authority

The snapshot is a transport representation of the currently retained custody-plus-Orthad state. It is not a replay log and does not acquire selection authority.

After restoration, the next primitive is derived from the restored state exactly as it would have been in uninterrupted execution.

## Canonical v1 layout

All integers are unsigned little-endian.

### Header: 96 bytes

| Offset | Width | Field |
|---:|---:|---|
| 0 | 8 | magic `QBLSNP01` |
| 8 | 4 | format version `1` |
| 12 | 4 | header size `96` |
| 16 | 8 | exact total byte length |
| 24 | 4 | axis record size `40` |
| 28 | 4 | flags, must be zero |
| 32 | 8 | `u` |
| 40 | 8 | `v` |
| 48 | 8 | domain `A` |
| 56 | 8 | local position `k` |
| 64 | 8 | quarter-turn count |
| 72 | 8 | retained axis count |
| 80 | 8 | CRC-64/ECMA-182 |
| 88 | 8 | reserved, must be zero |

The checksum is computed over the entire snapshot with bytes 80 through 87 treated as zero.

### Axis record: 40 bytes

| Offset | Width | Field |
|---:|---:|---|
| 0 | 8 | origin product low limb |
| 8 | 8 | origin product high limb |
| 16 | 8 | current product low limb |
| 24 | 8 | current product high limb |
| 32 | 4 | phase quadrant |
| 36 | 4 | active or latched flag |

## Forbidden fields

The canonical snapshot contains no:

- primitive word;
- word length or word capacity;
- last-N-symbol window;
- primitive count by letter;
- transition counter;
- step-64 marker;
- scheduler or cadence state;
- rolling hash used as a history substitute.

The integrity checksum authenticates bytes against accidental corruption. It does not represent history and has no evolution authority.

## Decode sequence

A reader must complete all checks before changing caller-owned state:

1. validate minimum and maximum length;
2. validate magic and supported version;
3. validate fixed record sizes and reserved fields;
4. validate exact total length and axis count bounds;
5. validate checksum;
6. decode into temporary storage;
7. validate pair, domain, local position, axis ordering, phase, flags, chain continuity, and active product;
8. commit all decoded fields together.

Any failure leaves the destination unchanged.

## File commit sequence

The Rust persistence crate performs:

```text
encode
-> create unique file in destination directory
-> write all bytes
-> sync temporary file
-> rename to destination
-> sync parent directory
```

This is the CP6 Linux durability boundary. It prevents a partially written snapshot from being published under the destination name. Storage-device guarantees remain subject to the host filesystem and hardware.

## Continuation requirement

For any accepted prefix within fixed-width range:

```text
uninterrupted(prefix + suffix)
==
snapshot(prefix) -> destroy live state -> restore -> execute(suffix)
```

No earlier primitive letters may be supplied during restoration or continuation.
