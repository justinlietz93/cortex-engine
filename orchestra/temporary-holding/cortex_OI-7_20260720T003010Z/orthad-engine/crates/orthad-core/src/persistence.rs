use alloc::vec::Vec;

use orthad_arithmetic::{ArithmeticError, BigInt, BigNat, GaussianRational, Sign};

use crate::canonical::{DOMAIN, RULE_LOCK_SHA256};
use crate::sha256::sha256;
use crate::{
    AxisRelation, CoreError, Hierarchy, LiftedState, PrimitiveState,
    PrimitiveWord, TickReceipt, TickWorkspace,
};

const SNAPSHOT_MAGIC: &[u8] = b"CORTEX-ORTHAD-SNAPSHOT\0";
const SNAPSHOT_VERSION: u8 = 0x01;
const BINDING_VERSION: u8 = 0x01;
const CHECKSUM_BYTES: usize = 32;

const CP12_MAGIC: &[u8; 8] = b"QBLCEL1\0";
const CP12_VERSION: u32 = 1;
const CP12_HEADER_BYTES: usize = 160;
const CP12_EXTENSION_MAGIC: &[u8] = b"CORTEX-ORTHAD-CP12-EXT\0";
const CP12_EXTENSION_VERSION: u8 = 0x01;

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct CellBinding {
    zone_key: u64,
    local_commit_id: u64,
    phase_fingerprint: u64,
    world_fingerprint: u64,
}

impl CellBinding {
    #[must_use]
    pub const fn new(
        zone_key: u64,
        local_commit_id: u64,
        phase_fingerprint: u64,
        world_fingerprint: u64,
    ) -> Self {
        Self {
            zone_key,
            local_commit_id,
            phase_fingerprint,
            world_fingerprint,
        }
    }

    #[must_use]
    pub const fn zone_key(self) -> u64 {
        self.zone_key
    }

    #[must_use]
    pub const fn local_commit_id(self) -> u64 {
        self.local_commit_id
    }

    #[must_use]
    pub const fn phase_fingerprint(self) -> u64 {
        self.phase_fingerprint
    }

    #[must_use]
    pub const fn world_fingerprint(self) -> u64 {
        self.world_fingerprint
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum SnapshotError {
    Core(CoreError),
    Truncated,
    InvalidMagic,
    UnsupportedVersion,
    WrongRuleLock,
    WrongCell,
    InvalidLength,
    InvalidChecksum,
    InvalidFingerprint,
    NonCanonical,
    InvalidCp12,
    InvalidReceipt,
    AlreadyResident,
    NotResident,
    NoSnapshot,
}

impl From<CoreError> for SnapshotError {
    fn from(error: CoreError) -> Self {
        Self::Core(error)
    }
}

impl From<ArithmeticError> for SnapshotError {
    fn from(error: ArithmeticError) -> Self {
        Self::Core(CoreError::Arithmetic(error))
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct SnapshotReceipt {
    binding: CellBinding,
    state_version: BigNat,
    state_fingerprint: [u8; 32],
    snapshot_checksum: [u8; 32],
    snapshot_bytes: usize,
}

impl SnapshotReceipt {
    #[must_use]
    pub const fn binding(&self) -> CellBinding {
        self.binding
    }

    #[must_use]
    pub const fn state_version(&self) -> &BigNat {
        &self.state_version
    }

    #[must_use]
    pub const fn state_fingerprint(&self) -> &[u8; 32] {
        &self.state_fingerprint
    }

    #[must_use]
    pub const fn snapshot_checksum(&self) -> &[u8; 32] {
        &self.snapshot_checksum
    }

    #[must_use]
    pub const fn snapshot_bytes(&self) -> usize {
        self.snapshot_bytes
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct RestoredSnapshot {
    state: LiftedState,
    receipt: SnapshotReceipt,
}

impl RestoredSnapshot {
    #[must_use]
    pub const fn state(&self) -> &LiftedState {
        &self.state
    }

    #[must_use]
    pub const fn receipt(&self) -> &SnapshotReceipt {
        &self.receipt
    }

    #[must_use]
    pub fn into_parts(self) -> (LiftedState, SnapshotReceipt) {
        (self.state, self.receipt)
    }
}

pub fn encode_snapshot(
    state: &LiftedState,
    binding: CellBinding,
) -> Result<(Vec<u8>, SnapshotReceipt), SnapshotError> {
    state.validate()?;
    let canonical = state.canonical_bytes()?;
    let mut output = Vec::new();
    append(&mut output, SNAPSHOT_MAGIC)?;
    push(&mut output, SNAPSHOT_VERSION)?;
    append(&mut output, &RULE_LOCK_SHA256)?;
    push(&mut output, BINDING_VERSION)?;
    encode_binding(&mut output, binding)?;
    encode_nat(&mut output, state.version())?;
    encode_uleb(&mut output, canonical.len())?;
    append(&mut output, &canonical)?;
    append(&mut output, state.fingerprint())?;
    let checksum = sha256(&output);
    append(&mut output, &checksum)?;
    let receipt = SnapshotReceipt {
        binding,
        state_version: state.version().try_clone()?,
        state_fingerprint: *state.fingerprint(),
        snapshot_checksum: checksum,
        snapshot_bytes: output.len(),
    };
    Ok((output, receipt))
}

pub fn decode_snapshot(
    bytes: &[u8],
    expected_binding: CellBinding,
) -> Result<RestoredSnapshot, SnapshotError> {
    if bytes.len() < CHECKSUM_BYTES {
        return Err(SnapshotError::Truncated);
    }
    let payload_length = bytes
        .len()
        .checked_sub(CHECKSUM_BYTES)
        .ok_or(SnapshotError::InvalidLength)?;
    let (payload, checksum_bytes) = bytes.split_at(payload_length);
    let checksum = array_32(checksum_bytes)?;
    if sha256(payload) != checksum {
        return Err(SnapshotError::InvalidChecksum);
    }

    let mut cursor = Cursor::new(payload);
    cursor.expect_outer(SNAPSHOT_MAGIC)?;
    if cursor.byte()? != SNAPSHOT_VERSION {
        return Err(SnapshotError::UnsupportedVersion);
    }
    if cursor.take(RULE_LOCK_SHA256.len())? != RULE_LOCK_SHA256 {
        return Err(SnapshotError::WrongRuleLock);
    }
    if cursor.byte()? != BINDING_VERSION {
        return Err(SnapshotError::UnsupportedVersion);
    }
    let binding = decode_binding(&mut cursor)?;
    if binding != expected_binding {
        return Err(SnapshotError::WrongCell);
    }
    let state_version = cursor.nat()?;
    let canonical_length = cursor.uleb()?;
    let canonical = cursor.take(canonical_length)?;
    let state_fingerprint = array_32(cursor.take(32)?)?;
    cursor.finish()?;

    if sha256(canonical) != state_fingerprint {
        return Err(SnapshotError::InvalidFingerprint);
    }
    let state = decode_canonical(canonical, state_version, state_fingerprint)?;
    state.validate_recurrence()?;
    let receipt = SnapshotReceipt {
        binding,
        state_version: state.version().try_clone()?,
        state_fingerprint,
        snapshot_checksum: checksum,
        snapshot_bytes: bytes.len(),
    };
    Ok(RestoredSnapshot { state, receipt })
}

#[derive(Debug)]
pub struct Cp12Snapshot<'a> {
    legacy_bytes: &'a [u8],
    restored: Option<RestoredSnapshot>,
}

impl<'a> Cp12Snapshot<'a> {
    #[must_use]
    pub const fn legacy_bytes(&self) -> &'a [u8] {
        self.legacy_bytes
    }

    #[must_use]
    pub const fn is_legacy_only(&self) -> bool {
        self.restored.is_none()
    }

    #[must_use]
    pub const fn restored(&self) -> Option<&RestoredSnapshot> {
        self.restored.as_ref()
    }

    #[must_use]
    pub fn into_restored(self) -> Option<RestoredSnapshot> {
        self.restored
    }
}

pub fn extend_cp12_snapshot(
    cp12_bytes: &[u8],
    binding: CellBinding,
    state: &LiftedState,
) -> Result<(Vec<u8>, SnapshotReceipt), SnapshotError> {
    let layout = cp12_layout(cp12_bytes)?;
    if layout.prefix_length != cp12_bytes.len() {
        return Err(SnapshotError::InvalidCp12);
    }
    layout.validate_binding(binding)?;
    let (snapshot, receipt) = encode_snapshot(state, binding)?;
    let required = cp12_bytes
        .len()
        .checked_add(CP12_EXTENSION_MAGIC.len())
        .and_then(|value| value.checked_add(1))
        .and_then(|value| value.checked_add(uleb_len(snapshot.len())))
        .and_then(|value| value.checked_add(snapshot.len()))
        .ok_or(SnapshotError::InvalidLength)?;
    let mut output = Vec::new();
    output
        .try_reserve_exact(required)
        .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
    output.extend_from_slice(cp12_bytes);
    output.extend_from_slice(CP12_EXTENSION_MAGIC);
    output.push(CP12_EXTENSION_VERSION);
    encode_uleb(&mut output, snapshot.len())?;
    output.extend_from_slice(&snapshot);
    Ok((output, receipt))
}

pub fn split_cp12_snapshot<'a>(
    bytes: &'a [u8],
    expected_binding: CellBinding,
) -> Result<Cp12Snapshot<'a>, SnapshotError> {
    let layout = cp12_layout(bytes)?;
    layout.validate_binding(expected_binding)?;
    let legacy_bytes = &bytes[..layout.prefix_length];
    if layout.prefix_length == bytes.len() {
        return Ok(Cp12Snapshot {
            legacy_bytes,
            restored: None,
        });
    }

    let mut cursor = Cursor::new(&bytes[layout.prefix_length..]);
    cursor.expect_outer(CP12_EXTENSION_MAGIC)?;
    if cursor.byte()? != CP12_EXTENSION_VERSION {
        return Err(SnapshotError::UnsupportedVersion);
    }
    let snapshot_length = cursor.uleb()?;
    let snapshot = cursor.take(snapshot_length)?;
    cursor.finish()?;
    let restored = decode_snapshot(snapshot, expected_binding)?;
    Ok(Cp12Snapshot {
        legacy_bytes,
        restored: Some(restored),
    })
}

pub struct LiftedResidency {
    binding: CellBinding,
    resident: Option<LiftedState>,
    snapshot: Option<Vec<u8>>,
    receipt: Option<SnapshotReceipt>,
}

impl LiftedResidency {
    pub fn new(binding: CellBinding, state: LiftedState) -> Result<Self, SnapshotError> {
        state.validate()?;
        Ok(Self {
            binding,
            resident: Some(state),
            snapshot: None,
            receipt: None,
        })
    }

    #[must_use]
    pub const fn from_snapshot(binding: CellBinding, snapshot: Vec<u8>) -> Self {
        Self {
            binding,
            resident: None,
            snapshot: Some(snapshot),
            receipt: None,
        }
    }

    #[must_use]
    pub const fn binding(&self) -> CellBinding {
        self.binding
    }

    #[must_use]
    pub const fn is_resident(&self) -> bool {
        self.resident.is_some()
    }

    #[must_use]
    pub const fn state(&self) -> Option<&LiftedState> {
        self.resident.as_ref()
    }

    #[must_use]
    pub fn snapshot_bytes(&self) -> Option<&[u8]> {
        self.snapshot.as_deref()
    }

    #[must_use]
    pub const fn snapshot_receipt(&self) -> Option<&SnapshotReceipt> {
        self.receipt.as_ref()
    }

    pub fn tick(&mut self, workspace: &mut TickWorkspace) -> Result<TickReceipt, SnapshotError> {
        let state = self.resident.as_ref().ok_or(SnapshotError::NotResident)?;
        let outcome = state.tick(workspace)?;
        let (next, receipt) = outcome.into_parts();
        self.resident = Some(next);
        Ok(receipt)
    }

    pub fn evict(&mut self) -> Result<&SnapshotReceipt, SnapshotError> {
        let (snapshot, receipt) = {
            let state = self.resident.as_ref().ok_or(SnapshotError::NotResident)?;
            let (snapshot, receipt) = encode_snapshot(state, self.binding)?;
            let verified = decode_snapshot(&snapshot, self.binding)?;
            if verified.state() != state || verified.receipt() != &receipt {
                return Err(SnapshotError::InvalidReceipt);
            }
            (snapshot, receipt)
        };
        self.snapshot = Some(snapshot);
        self.receipt = Some(receipt);
        self.resident = None;
        self.receipt.as_ref().ok_or(SnapshotError::InvalidReceipt)
    }

    pub fn install_snapshot(&mut self, bytes: Vec<u8>) -> Result<(), SnapshotError> {
        if self.resident.is_some() {
            return Err(SnapshotError::AlreadyResident);
        }
        if self.snapshot.is_none() {
            return Err(SnapshotError::NoSnapshot);
        }
        self.snapshot = Some(bytes);
        Ok(())
    }

    pub fn restore(&mut self) -> Result<&LiftedState, SnapshotError> {
        if self.resident.is_some() {
            return Err(SnapshotError::AlreadyResident);
        }
        let snapshot = self.snapshot.as_ref().ok_or(SnapshotError::NoSnapshot)?;
        let restored = decode_snapshot(snapshot, self.binding)?;
        if let Some(expected) = &self.receipt {
            if restored.receipt() != expected {
                return Err(SnapshotError::InvalidReceipt);
            }
        }
        let (state, _) = restored.into_parts();
        self.resident = Some(state);
        self.snapshot = None;
        self.receipt = None;
        self.resident.as_ref().ok_or(SnapshotError::InvalidReceipt)
    }
}

fn decode_canonical(
    bytes: &[u8],
    version: BigNat,
    fingerprint: [u8; 32],
) -> Result<LiftedState, SnapshotError> {
    let mut cursor = Cursor::new(bytes);
    cursor.expect_canonical(DOMAIN)?;
    if cursor.byte()? != 0x01 {
        return Err(SnapshotError::UnsupportedVersion);
    }
    if cursor.take(RULE_LOCK_SHA256.len())? != RULE_LOCK_SHA256 {
        return Err(SnapshotError::WrongRuleLock);
    }
    if cursor.byte()? != 0x06 {
        return Err(SnapshotError::NonCanonical);
    }

    let mut xi_frame = frame(&mut cursor, 0x01)?;
    let a = xi_frame.nat()?;
    let u = xi_frame.nat()?;
    let v = xi_frame.nat()?;
    let quarter_turns = xi_frame.nat()?;
    let k = xi_frame.nat()?;
    let j = xi_frame.nat()?;
    let word_length = xi_frame.uleb()?;
    let packed_length = word_length
        .checked_add(3)
        .ok_or(SnapshotError::InvalidLength)?
        / 4;
    let mut packed = Vec::new();
    packed
        .try_reserve_exact(packed_length)
        .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
    packed.extend_from_slice(xi_frame.take(packed_length)?);
    xi_frame.finish()?;
    let word = PrimitiveWord::from_packed(packed, word_length)?;
    let xi = PrimitiveState::from_snapshot(a, u, v, quarter_turns, k, j, word)?;

    let mut primary_frame = frame(&mut cursor, 0x02)?;
    if primary_frame.byte()? != 0x01 {
        return Err(SnapshotError::NonCanonical);
    }
    let completed_count = primary_frame.uleb()?;
    let layer_count = completed_count
        .checked_add(1)
        .ok_or(SnapshotError::InvalidLength)?;
    let mut completed = Vec::new();
    completed
        .try_reserve_exact(completed_count)
        .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
    let mut active = None;
    for layer_index in 0..layer_count {
        let point_count = primary_frame.uleb()?;
        let mut points = Vec::new();
        points
            .try_reserve_exact(point_count)
            .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
        for _ in 0..point_count {
            points.push(primary_frame.gaussian()?);
        }
        let layer = AxisRelation::from_snapshot(points)?;
        if layer_index < completed_count {
            completed.push(layer);
        } else {
            active = Some(layer);
        }
    }
    primary_frame.finish()?;
    let hierarchy = Hierarchy::from_snapshot(
        completed,
        active.ok_or(SnapshotError::NonCanonical)?,
    )?;

    exact_frame(&mut cursor, 0x03, &[0x01, 0x00])?;
    exact_frame(&mut cursor, 0x04, &[0x02, 0x00])?;
    exact_frame(&mut cursor, 0x05, &[0x01, 0x02, 0x03, 0x00])?;
    exact_frame(&mut cursor, 0x06, &[0x02, 0x01, 0x03, 0x00])?;
    cursor.finish()?;

    let state = LiftedState::from_snapshot(xi, hierarchy, version, fingerprint)?;
    if state.canonical_bytes()? != bytes {
        return Err(SnapshotError::NonCanonical);
    }
    Ok(state)
}

fn frame<'a>(cursor: &mut Cursor<'a>, expected_tag: u8) -> Result<Cursor<'a>, SnapshotError> {
    if cursor.byte()? != expected_tag {
        return Err(SnapshotError::NonCanonical);
    }
    let length = cursor.uleb()?;
    Ok(Cursor::new(cursor.take(length)?))
}

fn exact_frame(
    cursor: &mut Cursor<'_>,
    expected_tag: u8,
    expected_payload: &[u8],
) -> Result<(), SnapshotError> {
    let mut payload = frame(cursor, expected_tag)?;
    if payload.take(expected_payload.len())? != expected_payload {
        return Err(SnapshotError::NonCanonical);
    }
    payload.finish()
}

struct Cp12Layout {
    prefix_length: usize,
    zone_key: u64,
    local_commit_id: u64,
}

impl Cp12Layout {
    fn validate_binding(&self, binding: CellBinding) -> Result<(), SnapshotError> {
        if self.zone_key != binding.zone_key || self.local_commit_id != binding.local_commit_id {
            Err(SnapshotError::WrongCell)
        } else {
            Ok(())
        }
    }
}

fn cp12_layout(bytes: &[u8]) -> Result<Cp12Layout, SnapshotError> {
    if bytes.len() < CP12_HEADER_BYTES {
        return Err(SnapshotError::InvalidCp12);
    }
    if bytes.get(..CP12_MAGIC.len()) != Some(&CP12_MAGIC[..]) {
        return Err(SnapshotError::InvalidCp12);
    }
    if get_u32_le(bytes, 8)? != CP12_VERSION
        || usize::try_from(get_u32_le(bytes, 12)?).ok() != Some(CP12_HEADER_BYTES)
    {
        return Err(SnapshotError::InvalidCp12);
    }
    let prefix_length = usize::try_from(get_u64_le(bytes, 16)?)
        .map_err(|_| SnapshotError::InvalidLength)?;
    if prefix_length < CP12_HEADER_BYTES || prefix_length > bytes.len() {
        return Err(SnapshotError::InvalidCp12);
    }
    let world_offset = usize::try_from(get_u64_le(bytes, 144)?)
        .map_err(|_| SnapshotError::InvalidLength)?;
    let identity_end = world_offset
        .checked_add(24)
        .ok_or(SnapshotError::InvalidLength)?;
    if world_offset < CP12_HEADER_BYTES || identity_end > prefix_length {
        return Err(SnapshotError::InvalidCp12);
    }
    Ok(Cp12Layout {
        prefix_length,
        local_commit_id: get_u64_le(bytes, world_offset)?,
        zone_key: get_u64_le(bytes, world_offset + 16)?,
    })
}

fn get_u32_le(bytes: &[u8], offset: usize) -> Result<u32, SnapshotError> {
    let slice = bytes
        .get(offset..offset.checked_add(4).ok_or(SnapshotError::InvalidLength)?)
        .ok_or(SnapshotError::Truncated)?;
    Ok(u32::from_le_bytes([slice[0], slice[1], slice[2], slice[3]]))
}

fn get_u64_le(bytes: &[u8], offset: usize) -> Result<u64, SnapshotError> {
    let slice = bytes
        .get(offset..offset.checked_add(8).ok_or(SnapshotError::InvalidLength)?)
        .ok_or(SnapshotError::Truncated)?;
    Ok(u64::from_le_bytes([
        slice[0], slice[1], slice[2], slice[3],
        slice[4], slice[5], slice[6], slice[7],
    ]))
}

fn encode_binding(output: &mut Vec<u8>, binding: CellBinding) -> Result<(), SnapshotError> {
    append(output, &binding.zone_key.to_be_bytes())?;
    append(output, &binding.local_commit_id.to_be_bytes())?;
    append(output, &binding.phase_fingerprint.to_be_bytes())?;
    append(output, &binding.world_fingerprint.to_be_bytes())
}

fn decode_binding(cursor: &mut Cursor<'_>) -> Result<CellBinding, SnapshotError> {
    Ok(CellBinding {
        zone_key: cursor.u64_be()?,
        local_commit_id: cursor.u64_be()?,
        phase_fingerprint: cursor.u64_be()?,
        world_fingerprint: cursor.u64_be()?,
    })
}

struct Cursor<'a> {
    bytes: &'a [u8],
    position: usize,
}

impl<'a> Cursor<'a> {
    const fn new(bytes: &'a [u8]) -> Self {
        Self { bytes, position: 0 }
    }

    fn byte(&mut self) -> Result<u8, SnapshotError> {
        let value = *self.bytes.get(self.position).ok_or(SnapshotError::Truncated)?;
        self.position = self
            .position
            .checked_add(1)
            .ok_or(SnapshotError::InvalidLength)?;
        Ok(value)
    }

    fn take(&mut self, length: usize) -> Result<&'a [u8], SnapshotError> {
        let end = self
            .position
            .checked_add(length)
            .ok_or(SnapshotError::InvalidLength)?;
        let value = self
            .bytes
            .get(self.position..end)
            .ok_or(SnapshotError::Truncated)?;
        self.position = end;
        Ok(value)
    }

    fn expect_outer(&mut self, expected: &[u8]) -> Result<(), SnapshotError> {
        if self.take(expected.len())? == expected {
            Ok(())
        } else {
            Err(SnapshotError::InvalidMagic)
        }
    }

    fn expect_canonical(&mut self, expected: &[u8]) -> Result<(), SnapshotError> {
        if self.take(expected.len())? == expected {
            Ok(())
        } else {
            Err(SnapshotError::NonCanonical)
        }
    }

    fn finish(&self) -> Result<(), SnapshotError> {
        if self.position == self.bytes.len() {
            Ok(())
        } else {
            Err(SnapshotError::InvalidLength)
        }
    }

    fn u64_be(&mut self) -> Result<u64, SnapshotError> {
        let bytes = self.take(8)?;
        Ok(u64::from_be_bytes([
            bytes[0], bytes[1], bytes[2], bytes[3],
            bytes[4], bytes[5], bytes[6], bytes[7],
        ]))
    }

    fn uleb(&mut self) -> Result<usize, SnapshotError> {
        let mut value = 0_u128;
        let mut shift = 0_u32;
        let mut count = 0_usize;
        loop {
            let byte = self.byte()?;
            count = count.checked_add(1).ok_or(SnapshotError::InvalidLength)?;
            let low = u128::from(byte & 0x7f);
            let shifted = low.checked_shl(shift).ok_or(SnapshotError::InvalidLength)?;
            value = value.checked_add(shifted).ok_or(SnapshotError::InvalidLength)?;
            if byte & 0x80 == 0 {
                if count > 1 && low == 0 {
                    return Err(SnapshotError::NonCanonical);
                }
                return usize::try_from(value).map_err(|_| SnapshotError::InvalidLength);
            }
            shift = shift.checked_add(7).ok_or(SnapshotError::InvalidLength)?;
            if shift >= 128 {
                return Err(SnapshotError::InvalidLength);
            }
        }
    }

    fn nat(&mut self) -> Result<BigNat, SnapshotError> {
        let length = self.uleb()?;
        let magnitude = self.take(length)?;
        if magnitude.first() == Some(&0) {
            return Err(SnapshotError::NonCanonical);
        }
        Ok(BigNat::try_from_be_bytes(magnitude)?)
    }

    fn integer(&mut self) -> Result<BigInt, SnapshotError> {
        let sign = match self.byte()? {
            0x00 => Sign::Zero,
            0x01 => Sign::Positive,
            0x02 => Sign::Negative,
            _ => return Err(SnapshotError::NonCanonical),
        };
        let magnitude = self.nat()?;
        Ok(BigInt::from_parts(sign, magnitude)?)
    }

    fn gaussian(&mut self) -> Result<GaussianRational, SnapshotError> {
        let real = self.integer()?;
        let imaginary = self.integer()?;
        let denominator = self.nat()?;
        Ok(GaussianRational::try_new(real, imaginary, denominator)?)
    }
}

fn encode_nat(output: &mut Vec<u8>, value: &BigNat) -> Result<(), SnapshotError> {
    let magnitude = value.try_to_be_bytes()?;
    encode_uleb(output, magnitude.len())?;
    append(output, &magnitude)
}

fn encode_uleb(output: &mut Vec<u8>, mut value: usize) -> Result<(), SnapshotError> {
    loop {
        let mut byte = (value & 0x7f) as u8;
        value >>= 7;
        if value != 0 {
            byte |= 0x80;
        }
        push(output, byte)?;
        if value == 0 {
            return Ok(());
        }
    }
}

fn uleb_len(mut value: usize) -> usize {
    let mut length = 1;
    while value >= 0x80 {
        value >>= 7;
        length += 1;
    }
    length
}

fn push(output: &mut Vec<u8>, value: u8) -> Result<(), SnapshotError> {
    output
        .try_reserve_exact(1)
        .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
    output.push(value);
    Ok(())
}

fn append(output: &mut Vec<u8>, values: &[u8]) -> Result<(), SnapshotError> {
    output
        .try_reserve_exact(values.len())
        .map_err(|_| SnapshotError::Core(CoreError::Allocation))?;
    output.extend_from_slice(values);
    Ok(())
}

fn array_32(bytes: &[u8]) -> Result<[u8; 32], SnapshotError> {
    bytes.try_into().map_err(|_| SnapshotError::InvalidLength)
}

#[cfg(test)]
#[path = "persistence_tests.rs"]
mod tests;
