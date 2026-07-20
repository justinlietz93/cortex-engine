use phase_wide::{WideAxis, WideError, WidePhaseState, WidePhaseWorldCell};
use qbl_abi::{QblWideCustodyV0, QBL_WIDE_MAX_PAIR_LIMBS, QBL_WIDE_MAX_PRODUCT_LIMBS};
use std::error::Error;
use std::fmt;
use std::fs::{self, File, OpenOptions};
use std::io::{self, Write};
use std::path::{Path, PathBuf};
use world_core::{
    WorldCore, WorldFault, WorldImageV0, WorldSlotImageV0, ZoneHeaderV0, ZoneKey,
};

pub const SNAPSHOT_MAGIC: [u8; 8] = *b"QBLCEL1\0";
pub const SNAPSHOT_VERSION_V1: u32 = 1;
pub const HEADER_SIZE: usize = 160;
pub const AXIS_RECORD_SIZE: usize = 136;
pub const WORLD_HEADER_SIZE: usize = 64;
pub const OBJECT_RECORD_SIZE: usize = 64;
pub const OBJECT_CAPACITY: usize = 8;
pub const AXIS_CAPACITY: usize = 16;
pub const BUCKET_CAPACITY: usize = 16;
pub const FLAG_WORDLESS: u64 = 1;
pub const CHECKSUM_OFFSET: usize = 40;
pub const MAX_SNAPSHOT_SIZE: usize = HEADER_SIZE
    + AXIS_CAPACITY * AXIS_RECORD_SIZE
    + WORLD_HEADER_SIZE
    + OBJECT_CAPACITY * OBJECT_RECORD_SIZE;

pub type PersistedCell = WidePhaseWorldCell<AXIS_CAPACITY, OBJECT_CAPACITY, BUCKET_CAPACITY>;

#[derive(Debug)]
pub enum CellSnapshotError {
    InvalidCell,
    InvalidSnapshot,
    UnsupportedVersion(u32),
    ChecksumMismatch,
    Phase(WideError),
    World(WorldFault),
    Io(io::Error),
}

impl fmt::Display for CellSnapshotError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::InvalidCell => f.write_str("invalid combined Phase/world cell"),
            Self::InvalidSnapshot => f.write_str("invalid combined cell snapshot"),
            Self::UnsupportedVersion(version) => write!(f, "unsupported cell snapshot version {version}"),
            Self::ChecksumMismatch => f.write_str("combined cell snapshot checksum mismatch"),
            Self::Phase(error) => write!(f, "invalid retained Phase state: {error:?}"),
            Self::World(error) => write!(f, "invalid retained world state: {error:?}"),
            Self::Io(error) => write!(f, "combined cell snapshot I/O failed: {error}"),
        }
    }
}

impl Error for CellSnapshotError {
    fn source(&self) -> Option<&(dyn Error + 'static)> {
        match self {
            Self::Io(error) => Some(error),
            _ => None,
        }
    }
}

impl From<io::Error> for CellSnapshotError {
    fn from(value: io::Error) -> Self { Self::Io(value) }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct CellSnapshotReceipt {
    pub snapshot_version: u32,
    pub snapshot_bytes: usize,
    pub source_zone_key: u64,
    pub source_local_commit_id: u64,
    pub phase_fingerprint: u64,
    pub world_fingerprint: u64,
}

fn put_u16(bytes: &mut [u8], offset: usize, value: u16) {
    bytes[offset..offset + 2].copy_from_slice(&value.to_le_bytes());
}
fn put_u32(bytes: &mut [u8], offset: usize, value: u32) {
    bytes[offset..offset + 4].copy_from_slice(&value.to_le_bytes());
}
fn put_u64(bytes: &mut [u8], offset: usize, value: u64) {
    bytes[offset..offset + 8].copy_from_slice(&value.to_le_bytes());
}
fn get_u16(bytes: &[u8], offset: usize) -> Result<u16, CellSnapshotError> {
    let raw: [u8; 2] = bytes.get(offset..offset + 2)
        .ok_or(CellSnapshotError::InvalidSnapshot)?
        .try_into().map_err(|_| CellSnapshotError::InvalidSnapshot)?;
    Ok(u16::from_le_bytes(raw))
}
fn get_u32(bytes: &[u8], offset: usize) -> Result<u32, CellSnapshotError> {
    let raw: [u8; 4] = bytes.get(offset..offset + 4)
        .ok_or(CellSnapshotError::InvalidSnapshot)?
        .try_into().map_err(|_| CellSnapshotError::InvalidSnapshot)?;
    Ok(u32::from_le_bytes(raw))
}
fn get_u64(bytes: &[u8], offset: usize) -> Result<u64, CellSnapshotError> {
    let raw: [u8; 8] = bytes.get(offset..offset + 8)
        .ok_or(CellSnapshotError::InvalidSnapshot)?
        .try_into().map_err(|_| CellSnapshotError::InvalidSnapshot)?;
    Ok(u64::from_le_bytes(raw))
}

fn crc64_update(mut crc: u64, byte: u8) -> u64 {
    crc ^= u64::from(byte) << 56;
    for _ in 0..8 {
        crc = if crc & 0x8000_0000_0000_0000 != 0 {
            (crc << 1) ^ 0x42F0_E1EB_A9EA_3693
        } else {
            crc << 1
        };
    }
    crc
}

pub fn crc64_ecma(bytes: &[u8]) -> u64 {
    bytes.iter().enumerate().fold(0_u64, |crc, (index, byte)| {
        let value = if (CHECKSUM_OFFSET..CHECKSUM_OFFSET + 8).contains(&index) {
            0
        } else {
            *byte
        };
        crc64_update(crc, value)
    })
}

fn snapshot_size(axis_count: usize) -> Result<usize, CellSnapshotError> {
    if axis_count == 0 || axis_count > AXIS_CAPACITY {
        return Err(CellSnapshotError::InvalidCell);
    }
    Ok(HEADER_SIZE + axis_count * AXIS_RECORD_SIZE
        + WORLD_HEADER_SIZE + OBJECT_CAPACITY * OBJECT_RECORD_SIZE)
}

pub fn encode(cell: &PersistedCell) -> Result<(Vec<u8>, CellSnapshotReceipt), CellSnapshotError> {
    let phase = cell.phase();
    let world = cell.world().export_image();
    let size = snapshot_size(phase.axis_count())?;
    let world_offset = HEADER_SIZE + phase.axis_count() * AXIS_RECORD_SIZE;
    let mut bytes = vec![0_u8; size];
    bytes[..8].copy_from_slice(&SNAPSHOT_MAGIC);
    put_u32(&mut bytes, 8, SNAPSHOT_VERSION_V1);
    put_u32(&mut bytes, 12, HEADER_SIZE as u32);
    put_u64(&mut bytes, 16, size as u64);
    put_u32(&mut bytes, 24, AXIS_RECORD_SIZE as u32);
    put_u32(&mut bytes, 28, OBJECT_RECORD_SIZE as u32);
    put_u32(&mut bytes, 32, phase.axis_count() as u32);
    put_u32(&mut bytes, 36, OBJECT_CAPACITY as u32);
    put_u64(&mut bytes, 40, 0);
    put_u64(&mut bytes, 48, FLAG_WORDLESS);
    for (index, limb) in phase.custody().u.iter().enumerate() {
        put_u64(&mut bytes, 56 + index * 8, *limb);
    }
    for (index, limb) in phase.custody().v.iter().enumerate() {
        put_u64(&mut bytes, 88 + index * 8, *limb);
    }
    put_u64(&mut bytes, 120, phase.custody().domain);
    put_u64(&mut bytes, 128, phase.custody().local_position);
    put_u64(&mut bytes, 136, phase.custody().quarter_turns);
    put_u64(&mut bytes, 144, world_offset as u64);

    for (index, axis) in phase.axes().iter().enumerate() {
        let offset = HEADER_SIZE + index * AXIS_RECORD_SIZE;
        for (limb_index, limb) in axis.origin_product.iter().enumerate() {
            put_u64(&mut bytes, offset + limb_index * 8, *limb);
        }
        for (limb_index, limb) in axis.current_product.iter().enumerate() {
            put_u64(&mut bytes, offset + 64 + limb_index * 8, *limb);
        }
        put_u32(&mut bytes, offset + 128, axis.phase_quadrant);
        put_u32(&mut bytes, offset + 132, axis.flags);
    }

    put_u64(&mut bytes, world_offset, world.accepted_transition_id);
    put_u64(&mut bytes, world_offset + 8, world.next_object_key);
    put_u64(&mut bytes, world_offset + 16, world.zone.key.0);
    put_u32(&mut bytes, world_offset + 24, world.zone.schema_version);
    put_u32(&mut bytes, world_offset + 28, world.zone.generator_version);
    put_u32(&mut bytes, world_offset + 32, world.zone.content_rule_version);
    put_u32(&mut bytes, world_offset + 36, world.zone.next_generation_receipt);
    put_u32(&mut bytes, world_offset + 40, world.zone.object_count);
    put_u32(&mut bytes, world_offset + 44, world.zone.relation_count);
    put_u32(&mut bytes, world_offset + 48, world.zone.overlay_count);

    for (index, slot) in world.slots.iter().enumerate() {
        let offset = world_offset + WORLD_HEADER_SIZE + index * OBJECT_RECORD_SIZE;
        bytes[offset] = slot.alive;
        put_u32(&mut bytes, offset + 4, slot.generation);
        put_u64(&mut bytes, offset + 8, slot.object_key);
        put_u16(&mut bytes, offset + 16, slot.kind);
        put_u16(&mut bytes, offset + 18, slot.flags);
        put_u16(&mut bytes, offset + 20, slot.surface_site);
        put_u32(&mut bytes, offset + 24, slot.next_in_site);
        put_u32(&mut bytes, offset + 32, slot.pos_x as u32);
        put_u32(&mut bytes, offset + 36, slot.pos_y as u32);
        put_u32(&mut bytes, offset + 40, slot.pos_z as u32);
        put_u32(&mut bytes, offset + 44, slot.vel_x as u32);
        put_u32(&mut bytes, offset + 48, slot.vel_y as u32);
        put_u32(&mut bytes, offset + 52, slot.vel_z as u32);
        put_u16(&mut bytes, offset + 56, slot.orientation);
        put_u16(&mut bytes, offset + 58, slot.actor_health);
        put_u16(&mut bytes, offset + 60, slot.item_type);
        put_u16(&mut bytes, offset + 62, slot.item_stack);
    }

    let checksum = crc64_ecma(&bytes);
    put_u64(&mut bytes, CHECKSUM_OFFSET, checksum);
    let receipt = CellSnapshotReceipt {
        snapshot_version: SNAPSHOT_VERSION_V1,
        snapshot_bytes: size,
        source_zone_key: world.zone.key.0,
        source_local_commit_id: world.accepted_transition_id,
        phase_fingerprint: phase.diagnostic_fingerprint64(),
        world_fingerprint: cell.world().diagnostic_fingerprint64(),
    };
    Ok((bytes, receipt))
}

pub fn decode(bytes: &[u8]) -> Result<(PersistedCell, CellSnapshotReceipt), CellSnapshotError> {
    if bytes.len() < HEADER_SIZE || bytes.len() > MAX_SNAPSHOT_SIZE
        || bytes.get(..8) != Some(SNAPSHOT_MAGIC.as_slice())
    {
        return Err(CellSnapshotError::InvalidSnapshot);
    }
    let version = get_u32(bytes, 8)?;
    if version != SNAPSHOT_VERSION_V1 {
        return Err(CellSnapshotError::UnsupportedVersion(version));
    }
    let total_size = get_u64(bytes, 16)? as usize;
    let axis_count = get_u32(bytes, 32)? as usize;
    let object_capacity = get_u32(bytes, 36)? as usize;
    let world_offset = get_u64(bytes, 144)? as usize;
    if get_u32(bytes, 12)? as usize != HEADER_SIZE
        || get_u32(bytes, 24)? as usize != AXIS_RECORD_SIZE
        || get_u32(bytes, 28)? as usize != OBJECT_RECORD_SIZE
        || object_capacity != OBJECT_CAPACITY
        || get_u64(bytes, 48)? != FLAG_WORDLESS
        || get_u64(bytes, 152)? != 0
        || total_size != bytes.len()
        || snapshot_size(axis_count)? != bytes.len()
        || world_offset != HEADER_SIZE + axis_count * AXIS_RECORD_SIZE
    {
        return Err(CellSnapshotError::InvalidSnapshot);
    }
    if crc64_ecma(bytes) != get_u64(bytes, CHECKSUM_OFFSET)? {
        return Err(CellSnapshotError::ChecksumMismatch);
    }

    let mut custody = QblWideCustodyV0::identity();
    for index in 0..QBL_WIDE_MAX_PAIR_LIMBS {
        custody.u[index] = get_u64(bytes, 56 + index * 8)?;
        custody.v[index] = get_u64(bytes, 88 + index * 8)?;
    }
    custody.domain = get_u64(bytes, 120)?;
    custody.local_position = get_u64(bytes, 128)?;
    custody.quarter_turns = get_u64(bytes, 136)?;
    let mut axes = Vec::with_capacity(axis_count);
    for index in 0..axis_count {
        let offset = HEADER_SIZE + index * AXIS_RECORD_SIZE;
        let mut origin_product = [0_u64; QBL_WIDE_MAX_PRODUCT_LIMBS];
        let mut current_product = [0_u64; QBL_WIDE_MAX_PRODUCT_LIMBS];
        for limb_index in 0..QBL_WIDE_MAX_PRODUCT_LIMBS {
            origin_product[limb_index] = get_u64(bytes, offset + limb_index * 8)?;
            current_product[limb_index] = get_u64(bytes, offset + 64 + limb_index * 8)?;
        }
        axes.push(WideAxis {
            origin_product,
            current_product,
            phase_quadrant: get_u32(bytes, offset + 128)?,
            flags: get_u32(bytes, offset + 132)?,
        });
    }
    let phase = WidePhaseState::<AXIS_CAPACITY>::from_snapshot_parts(custody, &axes)
        .map_err(CellSnapshotError::Phase)?;

    if get_u32(bytes, world_offset + 52)? != 0 || get_u64(bytes, world_offset + 56)? != 0 {
        return Err(CellSnapshotError::InvalidSnapshot);
    }
    let zone = ZoneHeaderV0 {
        key: ZoneKey(get_u64(bytes, world_offset + 16)?),
        schema_version: get_u32(bytes, world_offset + 24)?,
        generator_version: get_u32(bytes, world_offset + 28)?,
        content_rule_version: get_u32(bytes, world_offset + 32)?,
        next_generation_receipt: get_u32(bytes, world_offset + 36)?,
        object_count: get_u32(bytes, world_offset + 40)?,
        relation_count: get_u32(bytes, world_offset + 44)?,
        overlay_count: get_u32(bytes, world_offset + 48)?,
    };
    let mut slots = [WorldSlotImageV0::EMPTY; OBJECT_CAPACITY];
    for (index, slot) in slots.iter_mut().enumerate() {
        let offset = world_offset + WORLD_HEADER_SIZE + index * OBJECT_RECORD_SIZE;
        if bytes[offset + 1..offset + 4] != [0, 0, 0]
            || get_u16(bytes, offset + 22)? != 0
            || get_u32(bytes, offset + 28)? != 0
        {
            return Err(CellSnapshotError::InvalidSnapshot);
        }
        *slot = WorldSlotImageV0 {
            alive: bytes[offset],
            generation: get_u32(bytes, offset + 4)?,
            object_key: get_u64(bytes, offset + 8)?,
            kind: get_u16(bytes, offset + 16)?,
            flags: get_u16(bytes, offset + 18)?,
            surface_site: get_u16(bytes, offset + 20)?,
            next_in_site: get_u32(bytes, offset + 24)?,
            pos_x: get_u32(bytes, offset + 32)? as i32,
            pos_y: get_u32(bytes, offset + 36)? as i32,
            pos_z: get_u32(bytes, offset + 40)? as i32,
            vel_x: get_u32(bytes, offset + 44)? as i32,
            vel_y: get_u32(bytes, offset + 48)? as i32,
            vel_z: get_u32(bytes, offset + 52)? as i32,
            orientation: get_u16(bytes, offset + 56)?,
            actor_health: get_u16(bytes, offset + 58)?,
            item_type: get_u16(bytes, offset + 60)?,
            item_stack: get_u16(bytes, offset + 62)?,
        };
    }
    let image = WorldImageV0 {
        accepted_transition_id: get_u64(bytes, world_offset)?,
        next_object_key: get_u64(bytes, world_offset + 8)?,
        zone,
        slots,
    };
    let world = WorldCore::<OBJECT_CAPACITY, BUCKET_CAPACITY>::from_image(&image)
        .map_err(CellSnapshotError::World)?;
    let cell = PersistedCell::from_snapshot_parts(phase, world)
        .map_err(CellSnapshotError::Phase)?;
    let receipt = CellSnapshotReceipt {
        snapshot_version: version,
        snapshot_bytes: bytes.len(),
        source_zone_key: cell.world().zone().key.0,
        source_local_commit_id: cell.local_commit_id(),
        phase_fingerprint: cell.phase().diagnostic_fingerprint64(),
        world_fingerprint: cell.world().diagnostic_fingerprint64(),
    };
    Ok((cell, receipt))
}

fn temporary_path(path: &Path) -> Result<PathBuf, CellSnapshotError> {
    let name = path.file_name().ok_or(CellSnapshotError::InvalidSnapshot)?;
    let mut temp_name = name.to_os_string();
    temp_name.push(format!(".tmp.{}", std::process::id()));
    Ok(path.with_file_name(temp_name))
}

pub fn save_atomic(path: &Path, cell: &PersistedCell) -> Result<CellSnapshotReceipt, CellSnapshotError> {
    let (bytes, receipt) = encode(cell)?;
    let temporary = temporary_path(path)?;
    let result = (|| {
        let mut file = OpenOptions::new().create(true).truncate(true).write(true).open(&temporary)?;
        file.write_all(&bytes)?;
        file.sync_all()?;
        fs::rename(&temporary, path)?;
        if let Some(parent) = path.parent() {
            File::open(parent)?.sync_all()?;
        }
        Ok(receipt)
    })();
    if result.is_err() {
        let _ = fs::remove_file(&temporary);
    }
    result
}

pub fn load(path: &Path) -> Result<(PersistedCell, CellSnapshotReceipt), CellSnapshotError> {
    decode(&fs::read(path)?)
}

#[cfg(test)]
mod tests {
    use super::*;
    use phase_wide::WideDisposition;
    use world_core::{AdmittedCauseV0, MutationIntentV0, TransitionScratch, ZoneCoord};

    type Scratch = TransitionScratch<8, 16, OBJECT_CAPACITY>;

    fn canonical_cell(transitions: u32) -> PersistedCell {
        let mut cell = PersistedCell::new(ZoneCoord::new(0, 0, 0).unwrap(), 4).unwrap();
        let mut scratch = Scratch::new();
        for sequence in 0..transitions {
            let causes = [AdmittedCauseV0::external_input(sequence, 0, 0)];
            let mut intents = [MutationIntentV0::ZERO; 1];
            let intent_slice: &[MutationIntentV0] = match sequence {
                0 => {
                    intents[0] = MutationIntentV0::spawn_actor(sequence, 100, 0);
                    &intents
                }
                1 => {
                    intents[0] = MutationIntentV0::replace_kinematics(
                        sequence, world_core::ObjectKey(1), 65_536, 131_072, 196_608, 1, -2, 3,
                    );
                    &intents
                }
                2 => {
                    intents[0] = MutationIntentV0::apply_health_delta(sequence, world_core::ObjectKey(1), -7);
                    &intents
                }
                _ => &[],
            };
            let result = cell.transact(&causes, intent_slice, &mut scratch).unwrap();
            assert_eq!(result.disposition, WideDisposition::Committed);
        }
        cell
    }

    #[test]
    fn combined_snapshot_roundtrip_and_continue() {
        let original = canonical_cell(500);
        let (bytes, receipt) = encode(&original).unwrap();
        assert_eq!(receipt.source_local_commit_id, 500);
        let (mut loaded, loaded_receipt) = decode(&bytes).unwrap();
        assert_eq!(loaded_receipt, receipt);
        assert_eq!(loaded, original);
        let mut uninterrupted = original;
        let mut left_scratch = Scratch::new();
        let mut right_scratch = Scratch::new();
        for sequence in 500..520 {
            let cause = [AdmittedCauseV0::external_input(sequence, 0, 0)];
            let left = uninterrupted.transact(&cause, &[], &mut left_scratch).unwrap();
            let right = loaded.transact(&cause, &[], &mut right_scratch).unwrap();
            assert_eq!(left.primitive, right.primitive);
        }
        assert_eq!(loaded, uninterrupted);
    }

    #[test]
    fn native_fixture_is_byte_exact() {
        let cell = canonical_cell(500);
        let (bytes, _) = encode(&cell).unwrap();
        let fixture = include_bytes!("../../../tests/golden/cp12_cell500.snap");
        assert_eq!(bytes.as_slice(), fixture);
    }

    #[test]
    fn independent_cell_snapshot_needs_no_region_barrier() {
        let first = canonical_cell(10);
        let middle = canonical_cell(30);
        let last = canonical_cell(50);
        let first_before = first.clone();
        let last_before = last.clone();
        let (bytes, receipt) = encode(&middle).unwrap();
        let (loaded, _) = decode(&bytes).unwrap();
        assert_eq!(loaded, middle);
        assert_eq!(first, first_before);
        assert_eq!(last, last_before);
        assert_eq!(receipt.source_local_commit_id, 30);
    }

    #[test]
    fn every_single_byte_corruption_is_rejected() {
        let cell = canonical_cell(45);
        let (bytes, _) = encode(&cell).unwrap();
        for index in 0..bytes.len() {
            let mut corrupted = bytes.clone();
            corrupted[index] ^= 0x01;
            assert!(decode(&corrupted).is_err(), "corruption at byte {index} was accepted");
        }
    }

    #[test]
    fn atomic_file_replace_and_process_style_resume() {
        let cell = canonical_cell(155);
        let path = std::env::temp_dir().join(format!("qbl-cp12-{}.snap", std::process::id()));
        let receipt = save_atomic(&path, &cell).unwrap();
        let (loaded, loaded_receipt) = load(&path).unwrap();
        fs::remove_file(&path).unwrap();
        assert_eq!(receipt, loaded_receipt);
        assert_eq!(loaded, cell);
    }

    #[test]
    fn snapshot_contains_no_word_or_global_coordination_state() {
        let cell = canonical_cell(15);
        let (bytes, _) = encode(&cell).unwrap();
        assert_eq!(get_u64(&bytes, 48).unwrap(), FLAG_WORDLESS);
        assert_eq!(bytes.windows(4).filter(|window| *window == b"word").count(), 0);
    }

    #[test]
    fn decoded_spare_capacity_is_not_authoritative() {
        let cell = canonical_cell(45);
        let (bytes, _) = encode(&cell).unwrap();
        let (loaded, _) = decode(&bytes).unwrap();
        assert_eq!(loaded.phase().pair_limb_limit(), QBL_WIDE_MAX_PAIR_LIMBS as u32);
        assert_eq!(loaded.phase().axes(), cell.phase().axes());
    }

    #[test]
    fn empty_slot_defaults_are_canonical() {
        assert_eq!(WorldSlotImageV0::EMPTY.surface_site, world_core::NON_SPATIAL_SITE);
        assert_eq!(WorldSlotImageV0::EMPTY.next_in_site, world_core::EMPTY_SLOT);
    }
}
