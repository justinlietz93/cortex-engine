# World Schema v0

## Status

Normative for `world_schema = 0`.

## 1. Coordinate model

### 1.1 Zone coordinate

A zone coordinate is three signed integers:

```rust
pub struct ZoneCoord {
    pub x: i32,
    pub y: i32,
    pub z: i32,
}
```

Each axis must lie in:

```text
-1,048,576 ..= 1,048,575
```

The exact collision-free packed key is:

```text
bias(a) = a + 1,048,576
ZoneKey = bias(x)
        | bias(y) << 21
        | bias(z) << 42
```

Bit 63 is zero. `u64::MAX` is reserved as the global-section sentinel and can never collide with a zone. Canonical zone order is ascending `ZoneKey`.

### 1.2 Zone extent

Each zone spans 32 simulation cells along each axis.

```text
ZONE_AXIS_BITS = 5
ZONE_EDGE_CELLS = 32
```

The zone is an address lattice, not a requirement that every world field allocate 32³ values.

Two canonical local indices are defined:

```text
SurfaceSite(x,z) = x | (z << 5)              // 0 .. 1,023
VolumeCell(x,y,z) = x | (z << 5) | (y << 10) // 0 .. 32,767
```

`x`, `y`, and `z` must each be in `0..32`.

### 1.3 Local position

Entity position is stored relative to its owning zone as signed Q16.16 cell units:

```rust
pub struct LocalPosQ16_16(pub i32);
pub struct VelocityQ16_16(pub i32);
```

The canonical in-zone position range is:

```text
0 <= raw < 32 << 16
```

Integration is performed in `i64`. After applying displacement, normalize with Euclidean division:

```text
zone_delta = value.div_euclid(32 << 16)
local_raw  = value.rem_euclid(32 << 16)
```

This preserves the exact global coordinate for positive and negative crossings. A resulting zone coordinate outside the legal 21-bit range is a hard world-boundary fault.

### 1.4 Other numeric types

| Type | Storage | Meaning |
|---|---:|---|
| `NormQ0_16` | `u16` | normalized `[0,1]` field |
| `SignedQ8_8` | `i16` | signed local field or height offset |
| `AngleTurnU16` | `u16` | one complete turn maps to `0..65,535` |
| `TickId` | `u64` | accepted authoritative tick |
| `ObjectKey` | `u64` | stable dynamic object identity; zero invalid |
| `Generation` | `u32` | runtime slot generation; zero invalid |

All multiplication and accumulation use declared wider intermediates. Narrowing uses one explicit rounding and saturation step.

## 2. Zone stores

A materialized zone contains separate stores. There is no universal `WorldCell` object.

### 2.1 Zone header

```rust
pub struct ZoneHeaderV0 {
    pub key: ZoneKey,
    pub schema_version: u32,
    pub generator_version: u32,
    pub content_rule_version: u32,
    pub next_generation_receipt: u32,
    pub object_count: u32,
    pub relation_count: u32,
    pub overlay_count: u32,
}
```

### 2.2 Surface store

The first vertical slice uses dense 32×32 surface arrays:

```text
height_q8_8[1024]       i16
material[1024]          u8
surface_flags[1024]     u8
moisture_q0_16[1024]    u16
temperature_q8_8[1024]  i16
occupancy_head[1024]    u32
pending_moisture[1024]  i32
pending_temperature[1024] i32
```

`u32::MAX` is the empty occupancy head. `u16::MAX` is the non-spatial `surface_site` sentinel used by carried objects. A non-spatial object is absent from every occupancy list. Pending arrays accumulate exact per-tick deltas and are reduced at the Xi kappa boundary.

A future volumetric subsystem may allocate `VolumeCell` pages, but it may not force every surface field into a dense 32³ record.

## 3. Object identity and storage

### 3.1 Stable and runtime identity

Every dynamic object has:

- `ObjectKey`: stable across zone movement, unload, save, and reload;
- `ObjectHandle { slot:u32, generation:u32 }`: valid only in one owning zone materialization.

`ObjectKey` values are allocated from one world-global monotonic counter during canonical commit order. Zero is invalid. Counter exhaustion is a fatal profile limit.

### 3.2 Slot allocation

Each zone has 2,048 object slots. A free-bitset allocator returns the lowest available slot. On removal:

1. the slot is detached from occupancy and indices;
2. generation increments;
3. generation zero is skipped;
4. if increment would wrap through zero, the slot is retired until migration or compaction.

This prevents stale handles from silently aliasing a new object.

### 3.3 Object store arrays

```text
alive_bits[2048]
generation[2048]        u32
object_key[2048]        u64
kind[2048]              u16
flags[2048]             u16
surface_site[2048]      u16
next_in_site[2048]      u32
pos_x[2048]             i32 Q16.16
pos_y[2048]             i32 Q16.16
pos_z[2048]             i32 Q16.16
vel_x[2048]             i32 Q16.16/tick
vel_y[2048]             i32 Q16.16/tick
vel_z[2048]             i32 Q16.16/tick
orientation[2048]       u16 turns
actor_health[2048]      u16
item_type[2048]         u16
item_stack[2048]        u16
```

Kind-specific fields are interpreted only for the matching kind. v0 kinds are:

```text
1 Actor
2 Item
```

The occupancy list for each surface site is maintained in ascending `ObjectKey` order. Picking up an item detaches it from occupancy, sets `surface_site = u16::MAX`, and keeps it in the owning zone through its stable key and relation. Dropping it performs the inverse operation. Simulation logic may therefore traverse site membership canonically without sorting.

### 3.4 Object-key lookup

Each zone owns a 4,096-bucket open-addressed table:

```text
bucket_key[4096]  u64
bucket_slot[4096] u32
bucket_state[4096] u8  // empty, occupied, tombstone
```

The table uses the profile v0 `mix64` finalizer defined in the Xi generation contract and linear probing. Load may never exceed 0.5. Rebuild occurs only at zone load or explicit compaction, never implicitly inside a hot tick.

## 4. Relation store

Relations are local semantic edges distinct from connectome bonds.

Each zone has 8,192 relation slots:

```text
alive_bits[8192]
generation[8192]  u32
source_key[8192]  u64
target_key[8192]  u64
kind[8192]        u16
flags[8192]       u16
value_q16_16[8192] i32
next_from_source[8192] u32
```

Allocation uses the lowest free slot. Duplicate `(source,target,kind)` relations are rejected unless the relation kind explicitly declares multiplicity.

v0 relation kind:

```text
1 Carries
```

## 5. Generated base and overlay

Generated surface data is not duplicated into dynamic object slots unless it becomes independently causal.

A zone owns:

- generation receipts;
- immutable generated base fields or a disposable materialized cache;
- up to 4,096 overlay records before required compaction;
- causal object, relation, and phase-work state.

Generated semantic IDs use the exact 128-bit composition:

```text
bits 0..62    ZoneKey
bits 63..94   zone-local receipt_id (32 bits)
bits 95..109  local site/cell index (15 bits)
bits 110..117 content channel (8 bits)
bits 118..127 ordinal (10 bits)
```

This ID is collision-free within the declared field widths. Generator and content-rule versions live in the referenced generation receipt.

## 6. Dirty pages and hashes

Authoritative arrays are divided into logical 4 KiB hash pages. Commit marks touched pages dirty. Only dirty pages are rehashed. The world hash is composed from:

```text
Xi semantic state root
+ global counter root
+ ordered zone roots
+ phase-work root
+ causal subsystem roots
```

The canonical digest is BLAKE3-256. Derived caches and renderer state are excluded.

## 7. Schema invariants

- A runtime handle never crosses persistence or zone ownership boundaries without its stable `ObjectKey`.
- A zone transfer allocates a new destination slot but preserves the `ObjectKey`.
- Slot order and free-list state are authoritative for same-build replay but not used as generated semantic identity.
- No authoritative logic depends on standard-library hash iteration order.
- Every array length is fixed by the v0 profile.
- No hot store grows during an accepted tick.
