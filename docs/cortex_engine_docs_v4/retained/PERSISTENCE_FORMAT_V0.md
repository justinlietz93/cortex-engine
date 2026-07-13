# Persistence Format v0

## Status

Normative for `persistence_format = 0`.

## 1. Two representations

The engine uses two different representations because portability and direct loading have different requirements.

### Canonical checkpoint

- authoritative;
- explicit little-endian fields;
- pointer-free;
- independent of Rust struct padding;
- valid across compatible builds and machines;
- protected by per-section CRC32C and whole-file BLAKE3-256.

### Packed zone image

- disposable cache;
- profile-specific;
- 64-byte block alignment;
- directly readable or memory-mappable only after complete validation;
- never the only copy of persistent history.

## 2. Canonical checkpoint header

`CheckpointHeaderV0` is exactly 128 bytes.

| Offset | Size | Field |
|---:|---:|---|
| 0 | 8 | magic `XIWLDV0\0` |
| 8 | 2 | header bytes = 128 |
| 10 | 2 | persistence format version |
| 12 | 4 | flags |
| 16 | 4 | endian marker `0x01020304` |
| 20 | 4 | section count |
| 24 | 8 | accepted tick |
| 32 | 8 | world root low |
| 40 | 8 | world root high |
| 48 | 4 | Xi semantic version |
| 52 | 4 | phase route version |
| 56 | 4 | generator version |
| 60 | 4 | world schema version |
| 64 | 4 | mutation protocol version |
| 68 | 4 | hash profile version |
| 72 | 4 | active zone count |
| 76 | 4 | reserved zero |
| 80 | 32 | Xi semantic state digest |
| 112 | 4 | header CRC32C with this field zeroed |
| 116 | 4 | directory CRC32C |
| 120 | 8 | reserved zero |

Unknown nonzero reserved fields are rejected in v0.

## 3. Section directory

Each directory entry is exactly 40 bytes:

| Offset | Size | Field |
|---:|---:|---|
| 0 | 2 | section kind |
| 2 | 2 | section version |
| 4 | 4 | flags |
| 8 | 8 | zone key; `u64::MAX` for global section |
| 16 | 8 | file offset |
| 24 | 8 | byte length |
| 32 | 4 | logical element count |
| 36 | 4 | section CRC32C |

Entries are ordered by `(section_kind, zone_key)`. Offsets are 64-byte aligned. Sections may not overlap.

## 4. Canonical sections

v0 section kinds:

```text
1 XiState
2 GlobalCounters
3 ZoneDirectory
4 GenerationReceipts
5 ZoneSurfaceBase
6 ZoneOverlay
7 ZoneObjects
8 ZoneRelations
9 PhaseWork
10 BoundaryQueues
11 ConnectomeCausalState
12 JournalCursor
13 CanonicalPageHashes
```

A section whose subsystem is disabled may be absent only where explicitly allowed by its section contract.

### 4.1 `ZoneSurfaceBase` payload v0

The canonical payload is:

```text
zone_key        u64 little-endian
receipt_id      u32 little-endian
site_count      u32 little-endian = 1024
height_q8_8     1024 × i16 little-endian
material        1024 × u8
surface_flags   1024 × u8
moisture_q0_16  1024 × u16 little-endian
temperature_q8_8 1024 × i16 little-endian
```

The payload is exactly 8,208 bytes. The generator v0 fixture and digest are fixed in `spec/GENERATOR_GOLDEN_VECTORS_V0.md`.

## 5. Journal records

Each journal record is:

```text
32-byte header
payload bytes
zero padding to 8-byte boundary
32-byte chained BLAKE3 record hash
```

Header fields:

| Offset | Size | Field |
|---:|---:|---|
| 0 | 4 | magic `XJRN` |
| 4 | 2 | journal version |
| 6 | 2 | record kind |
| 8 | 8 | accepted tick |
| 16 | 4 | sequence within tick |
| 20 | 4 | payload length |
| 24 | 4 | payload CRC32C |
| 28 | 4 | flags |

Record hash:

```text
BLAKE3(previous_record_hash || header || payload || padding)
```

The first record uses 32 zero bytes as the previous hash.

## 6. Journal durability model

Commit reserves space in an 8 MiB in-memory journal ring before mutating world state. The canonical tick record enters the ring as part of atomic commit. A disk writer drains the ring in order.

If the ring cannot reserve the complete next record, the simulation applies backpressure and does not advance Xi or world state. Authoritative records are never dropped.

The default checkpoint interval is 4,096 accepted ticks. A manual save or clean shutdown may force an earlier checkpoint.

## 7. Packed zone image

A `ZoneImageV0` cache is valid only when all of these match:

- profile name and profile hash;
- little-endian marker;
- world schema version;
- generator and content-rule versions;
- zone key;
- base, overlay, object, relation, and causal roots;
- declared alignment and section lengths;
- whole-image BLAKE3 digest.

Failure falls back to canonical reconstruction. A cache mismatch is not world corruption.

## 8. Canonical ordering

Persistence does not serialize hash-table bucket order as semantic order.

Canonical object order is ascending `ObjectKey`.
Canonical relation order is `(source_key,target_key,kind)`.
Canonical generation receipt order is `receipt_id`.
Canonical overlay order is `(generated_id,operation,field)`.
Canonical zone order is `ZoneKey`.

## 9. Migration

A migration reads one complete older canonical checkpoint and writes a new checkpoint. It may not silently reinterpret bytes in place.

Every migration fixture must include:

- source checkpoint digest;
- destination checkpoint digest;
- semantic state hash before and after;
- explicit lossy or lossless classification;
- rollback behavior on failure.
