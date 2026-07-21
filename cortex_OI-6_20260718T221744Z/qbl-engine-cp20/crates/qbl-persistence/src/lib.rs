use qbl_abi::{
    QblOrthadAxisU128, QblOrthadLocalStateU64, QBL_MAX_U64_DOMAIN,
    QBL_ORTHAD_AXIS_ACTIVE, QBL_ORTHAD_AXIS_LATCHED, QBL_SNAPSHOT_AXIS_SIZE,
    QBL_SNAPSHOT_CHECKSUM_OFFSET, QBL_SNAPSHOT_HEADER_SIZE, QBL_SNAPSHOT_MAGIC,
    QBL_SNAPSHOT_VERSION_V1,
};
use std::error::Error;
use std::fmt;
use std::fs::{self, File, OpenOptions};
use std::io::{self, Write};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicU64, Ordering};

const MAX_AXES: usize = QBL_MAX_U64_DOMAIN as usize + 1;
const MAX_SNAPSHOT_SIZE: usize = QBL_SNAPSHOT_HEADER_SIZE + MAX_AXES * QBL_SNAPSHOT_AXIS_SIZE;
static TEMP_SEQUENCE: AtomicU64 = AtomicU64::new(0);

#[derive(Debug)]
pub enum SnapshotError {
    InvalidPair,
    DomainRange,
    InvalidState,
    InvalidOrthad,
    InvalidSnapshot,
    UnsupportedVersion(u32),
    ChecksumMismatch,
    AxisCapacity,
    Io(io::Error),
}

impl fmt::Display for SnapshotError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::InvalidPair => f.write_str("invalid ordered pair"),
            Self::DomainRange => f.write_str("domain exceeds the fixed-width kernel range"),
            Self::InvalidState => f.write_str("invalid primitive custody state"),
            Self::InvalidOrthad => f.write_str("invalid retained local Orthad state"),
            Self::InvalidSnapshot => f.write_str("invalid wordless snapshot"),
            Self::UnsupportedVersion(version) => {
                write!(f, "unsupported snapshot version {version}")
            }
            Self::ChecksumMismatch => f.write_str("snapshot checksum mismatch"),
            Self::AxisCapacity => f.write_str("axis capacity is insufficient"),
            Self::Io(error) => write!(f, "snapshot I/O failed: {error}"),
        }
    }
}

impl Error for SnapshotError {
    fn source(&self) -> Option<&(dyn Error + 'static)> {
        match self {
            Self::Io(error) => Some(error),
            _ => None,
        }
    }
}

impl From<io::Error> for SnapshotError {
    fn from(value: io::Error) -> Self {
        Self::Io(value)
    }
}

#[derive(Clone, Debug)]
pub struct OwnedOrthadState {
    pub u: u64,
    pub v: u64,
    pub domain: u64,
    pub local_position: u64,
    pub quarter_turns: u64,
    axes: Vec<QblOrthadAxisU128>,
    axis_count: usize,
}

impl PartialEq for OwnedOrthadState {
    fn eq(&self, other: &Self) -> bool {
        if self.u != other.u
            || self.v != other.v
            || self.domain != other.domain
            || self.local_position != other.local_position
            || self.quarter_turns != other.quarter_turns
            || self.axis_count != other.axis_count
        {
            return false;
        }

        match (
            self.axes.get(..self.axis_count),
            other.axes.get(..other.axis_count),
        ) {
            (Some(left), Some(right)) => left == right,
            (None, None) => self.axes == other.axes,
            _ => false,
        }
    }
}

impl Eq for OwnedOrthadState {}

impl OwnedOrthadState {
    pub fn identity() -> Self {
        Self {
            u: 1,
            v: 1,
            domain: 0,
            local_position: 0,
            quarter_turns: 0,
            axes: vec![QblOrthadAxisU128::identity(1, 0)],
            axis_count: 1,
        }
    }

    pub fn from_parts(
        u: u64,
        v: u64,
        domain: u64,
        local_position: u64,
        quarter_turns: u64,
        axes: Vec<QblOrthadAxisU128>,
    ) -> Result<Self, SnapshotError> {
        let state = Self {
            u,
            v,
            domain,
            local_position,
            quarter_turns,
            axis_count: axes.len(),
            axes,
        };
        state.validate()?;
        Ok(state)
    }

    pub fn axis_count(&self) -> usize {
        self.axis_count
    }

    pub fn axis_capacity(&self) -> usize {
        self.axes.len()
    }

    pub fn axes(&self) -> &[QblOrthadAxisU128] {
        &self.axes[..self.axis_count]
    }

    pub fn ensure_axis_capacity(&mut self, required: usize) -> Result<(), SnapshotError> {
        if required > MAX_AXES {
            return Err(SnapshotError::AxisCapacity);
        }
        if self.axes.len() < required {
            self.axes.resize(required, QblOrthadAxisU128::default());
        }
        Ok(())
    }

    pub fn with_ffi_mut<R>(
        &mut self,
        operation: impl FnOnce(&mut QblOrthadLocalStateU64) -> R,
    ) -> R {
        let mut state = QblOrthadLocalStateU64::new(
            self.domain,
            self.local_position,
            self.quarter_turns,
            self.u,
            self.v,
            self.axes.as_mut_ptr(),
            self.axes.len() as u64,
            self.axis_count as u64,
        );
        let result = operation(&mut state);
        self.u = state.u;
        self.v = state.v;
        self.domain = state.domain;
        self.local_position = state.local_position;
        self.quarter_turns = state.quarter_turns;
        self.axis_count = state.axis_count as usize;
        result
    }

    pub fn ffi_view(&self) -> QblOrthadLocalStateU64 {
        QblOrthadLocalStateU64::new(
            self.domain,
            self.local_position,
            self.quarter_turns,
            self.u,
            self.v,
            self.axes.as_ptr().cast_mut(),
            self.axes.len() as u64,
            self.axis_count as u64,
        )
    }

    pub fn validate(&self) -> Result<(), SnapshotError> {
        validate_components(
            self.u,
            self.v,
            self.domain,
            self.local_position,
            self.axis_count,
            self.axes(),
        )
    }
}

fn validate_components(
    u: u64,
    v: u64,
    domain: u64,
    local_position: u64,
    axis_count: usize,
    axes: &[QblOrthadAxisU128],
) -> Result<(), SnapshotError> {
    if u == 0 || u > v {
        return Err(SnapshotError::InvalidPair);
    }
    if domain > QBL_MAX_U64_DOMAIN {
        return Err(SnapshotError::DomainRange);
    }
    let phase_positions = 6_u64 << domain;
    if local_position >= phase_positions {
        return Err(SnapshotError::InvalidState);
    }
    if axis_count == 0
        || axis_count > MAX_AXES
        || axis_count != domain as usize + 1
        || axes.len() != axis_count
    {
        return Err(SnapshotError::InvalidOrthad);
    }

    for (index, axis) in axes.iter().enumerate() {
        let expected = if index + 1 == axis_count {
            QBL_ORTHAD_AXIS_ACTIVE
        } else {
            QBL_ORTHAD_AXIS_LATCHED
        };
        if axis.flags != expected
            || axis.phase_quadrant > 3
            || (axis.origin_product_lo == 0 && axis.origin_product_hi == 0)
            || (axis.current_product_lo == 0 && axis.current_product_hi == 0)
        {
            return Err(SnapshotError::InvalidOrthad);
        }
        if let Some(next) = axes.get(index + 1) {
            if axis.current_product_lo != next.origin_product_lo
                || axis.current_product_hi != next.origin_product_hi
            {
                return Err(SnapshotError::InvalidOrthad);
            }
        }
    }

    let active = axes.last().ok_or(SnapshotError::InvalidOrthad)?;
    let product = u128::from(u) * u128::from(v);
    if active.phase_quadrant != (local_position & 3) as u32
        || active.current_product_lo != product as u64
        || active.current_product_hi != (product >> 64) as u64
    {
        return Err(SnapshotError::InvalidOrthad);
    }
    Ok(())
}

fn put_u32(bytes: &mut [u8], offset: usize, value: u32) {
    bytes[offset..offset + 4].copy_from_slice(&value.to_le_bytes());
}

fn put_u64(bytes: &mut [u8], offset: usize, value: u64) {
    bytes[offset..offset + 8].copy_from_slice(&value.to_le_bytes());
}

fn get_u32(bytes: &[u8], offset: usize) -> Result<u32, SnapshotError> {
    let raw: [u8; 4] = bytes
        .get(offset..offset + 4)
        .ok_or(SnapshotError::InvalidSnapshot)?
        .try_into()
        .map_err(|_| SnapshotError::InvalidSnapshot)?;
    Ok(u32::from_le_bytes(raw))
}

fn get_u64(bytes: &[u8], offset: usize) -> Result<u64, SnapshotError> {
    let raw: [u8; 8] = bytes
        .get(offset..offset + 8)
        .ok_or(SnapshotError::InvalidSnapshot)?
        .try_into()
        .map_err(|_| SnapshotError::InvalidSnapshot)?;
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
    bytes.iter().fold(0_u64, |crc, byte| crc64_update(crc, *byte))
}

fn snapshot_crc(bytes: &[u8]) -> u64 {
    bytes.iter().enumerate().fold(0_u64, |crc, (index, byte)| {
        let value = if (QBL_SNAPSHOT_CHECKSUM_OFFSET
            ..QBL_SNAPSHOT_CHECKSUM_OFFSET + 8)
            .contains(&index)
        {
            0
        } else {
            *byte
        };
        crc64_update(crc, value)
    })
}

pub fn encode(state: &OwnedOrthadState) -> Result<Vec<u8>, SnapshotError> {
    state.validate()?;
    let size = QBL_SNAPSHOT_HEADER_SIZE + state.axis_count * QBL_SNAPSHOT_AXIS_SIZE;
    let mut bytes = vec![0_u8; size];
    bytes[..QBL_SNAPSHOT_MAGIC.len()].copy_from_slice(&QBL_SNAPSHOT_MAGIC);
    put_u32(&mut bytes, 8, QBL_SNAPSHOT_VERSION_V1);
    put_u32(&mut bytes, 12, QBL_SNAPSHOT_HEADER_SIZE as u32);
    put_u64(&mut bytes, 16, size as u64);
    put_u32(&mut bytes, 24, QBL_SNAPSHOT_AXIS_SIZE as u32);
    put_u32(&mut bytes, 28, 0);
    put_u64(&mut bytes, 32, state.u);
    put_u64(&mut bytes, 40, state.v);
    put_u64(&mut bytes, 48, state.domain);
    put_u64(&mut bytes, 56, state.local_position);
    put_u64(&mut bytes, 64, state.quarter_turns);
    put_u64(&mut bytes, 72, state.axis_count as u64);
    put_u64(&mut bytes, QBL_SNAPSHOT_CHECKSUM_OFFSET, 0);
    put_u64(&mut bytes, 88, 0);

    for (index, axis) in state.axes().iter().enumerate() {
        let offset = QBL_SNAPSHOT_HEADER_SIZE + index * QBL_SNAPSHOT_AXIS_SIZE;
        put_u64(&mut bytes, offset, axis.origin_product_lo);
        put_u64(&mut bytes, offset + 8, axis.origin_product_hi);
        put_u64(&mut bytes, offset + 16, axis.current_product_lo);
        put_u64(&mut bytes, offset + 24, axis.current_product_hi);
        put_u32(&mut bytes, offset + 32, axis.phase_quadrant);
        put_u32(&mut bytes, offset + 36, axis.flags);
    }

    let checksum = snapshot_crc(&bytes);
    put_u64(&mut bytes, QBL_SNAPSHOT_CHECKSUM_OFFSET, checksum);
    Ok(bytes)
}

pub fn decode(bytes: &[u8]) -> Result<OwnedOrthadState, SnapshotError> {
    if bytes.len() < QBL_SNAPSHOT_HEADER_SIZE || bytes.len() > MAX_SNAPSHOT_SIZE {
        return Err(SnapshotError::InvalidSnapshot);
    }
    if bytes.get(..8) != Some(QBL_SNAPSHOT_MAGIC.as_slice()) {
        return Err(SnapshotError::InvalidSnapshot);
    }
    let version = get_u32(bytes, 8)?;
    if version != QBL_SNAPSHOT_VERSION_V1 {
        return Err(SnapshotError::UnsupportedVersion(version));
    }
    if get_u32(bytes, 12)? as usize != QBL_SNAPSHOT_HEADER_SIZE
        || get_u32(bytes, 24)? as usize != QBL_SNAPSHOT_AXIS_SIZE
        || get_u32(bytes, 28)? != 0
        || get_u64(bytes, 88)? != 0
    {
        return Err(SnapshotError::InvalidSnapshot);
    }

    let total = usize::try_from(get_u64(bytes, 16)?)
        .map_err(|_| SnapshotError::InvalidSnapshot)?;
    let axis_count = usize::try_from(get_u64(bytes, 72)?)
        .map_err(|_| SnapshotError::InvalidSnapshot)?;
    let expected = QBL_SNAPSHOT_HEADER_SIZE
        .checked_add(
            axis_count
                .checked_mul(QBL_SNAPSHOT_AXIS_SIZE)
                .ok_or(SnapshotError::InvalidSnapshot)?,
        )
        .ok_or(SnapshotError::InvalidSnapshot)?;
    if axis_count == 0 || axis_count > MAX_AXES || total != expected || total != bytes.len() {
        return Err(SnapshotError::InvalidSnapshot);
    }
    if snapshot_crc(bytes) != get_u64(bytes, QBL_SNAPSHOT_CHECKSUM_OFFSET)? {
        return Err(SnapshotError::ChecksumMismatch);
    }

    let mut axes = Vec::with_capacity(axis_count);
    for index in 0..axis_count {
        let offset = QBL_SNAPSHOT_HEADER_SIZE + index * QBL_SNAPSHOT_AXIS_SIZE;
        axes.push(QblOrthadAxisU128 {
            origin_product_lo: get_u64(bytes, offset)?,
            origin_product_hi: get_u64(bytes, offset + 8)?,
            current_product_lo: get_u64(bytes, offset + 16)?,
            current_product_hi: get_u64(bytes, offset + 24)?,
            phase_quadrant: get_u32(bytes, offset + 32)?,
            flags: get_u32(bytes, offset + 36)?,
        });
    }

    OwnedOrthadState::from_parts(
        get_u64(bytes, 32)?,
        get_u64(bytes, 40)?,
        get_u64(bytes, 48)?,
        get_u64(bytes, 56)?,
        get_u64(bytes, 64)?,
        axes,
    )
    .map_err(|_| SnapshotError::InvalidSnapshot)
}

fn temporary_path(path: &Path) -> Result<PathBuf, SnapshotError> {
    let parent = path.parent().filter(|parent| !parent.as_os_str().is_empty()).unwrap_or(Path::new("."));
    let name = path
        .file_name()
        .ok_or(SnapshotError::InvalidSnapshot)?
        .to_string_lossy();
    let sequence = TEMP_SEQUENCE.fetch_add(1, Ordering::Relaxed);
    Ok(parent.join(format!(
        ".{name}.tmp-{}-{sequence}",
        std::process::id()
    )))
}

pub fn save_atomic(path: impl AsRef<Path>, state: &OwnedOrthadState) -> Result<(), SnapshotError> {
    let path = path.as_ref();
    let bytes = encode(state)?;
    let parent = path.parent().filter(|parent| !parent.as_os_str().is_empty()).unwrap_or(Path::new("."));
    let temp = temporary_path(path)?;

    let result = (|| -> Result<(), SnapshotError> {
        let mut file = OpenOptions::new()
            .write(true)
            .create_new(true)
            .open(&temp)?;
        file.write_all(&bytes)?;
        file.sync_all()?;
        drop(file);
        fs::rename(&temp, path)?;
        File::open(parent)?.sync_all()?;
        Ok(())
    })();

    if result.is_err() {
        let _ = fs::remove_file(&temp);
    }
    result
}

pub fn load(path: impl AsRef<Path>) -> Result<OwnedOrthadState, SnapshotError> {
    let path = path.as_ref();
    let metadata = fs::metadata(path)?;
    let length = usize::try_from(metadata.len()).map_err(|_| SnapshotError::InvalidSnapshot)?;
    if length < QBL_SNAPSHOT_HEADER_SIZE || length > MAX_SNAPSHOT_SIZE {
        return Err(SnapshotError::InvalidSnapshot);
    }
    decode(&fs::read(path)?)
}

#[cfg(test)]
mod tests {
    use super::*;
    use qbl_abi::{QblStatus, QblTransitionU64};
    use std::time::{SystemTime, UNIX_EPOCH};

    fn step_once(state: &mut OwnedOrthadState) {
        loop {
            let mut receipt = QblTransitionU64::default();
            let status = state.with_ffi_mut(|ffi| qbl_kernel::step_orthad_local(ffi, &mut receipt));
            if status == QblStatus::ORTHAD_FULL {
                state.ensure_axis_capacity(state.axis_capacity() + 1).unwrap();
                continue;
            }
            assert!(status.is_ok(), "step failed with {status:?}");
            return;
        }
    }

    fn run(steps: usize) -> OwnedOrthadState {
        let mut state = OwnedOrthadState::identity();
        state.ensure_axis_capacity(8).unwrap();
        for _ in 0..steps {
            step_once(&mut state);
        }
        state
    }

    fn unique_path(name: &str) -> PathBuf {
        let stamp = SystemTime::now()
            .duration_since(UNIX_EPOCH)
            .unwrap()
            .as_nanos();
        std::env::temp_dir().join(format!("qbl-cp6-{name}-{}-{stamp}.snap", std::process::id()))
    }

    #[test]
    fn crc64_standard_vector() {
        assert_eq!(crc64_ecma(b"123456789"), 0x6C40_DF5F_0B49_7347);
        assert_eq!(qbl_kernel::snapshot_crc64(b"123456789"), 0x6C40_DF5F_0B49_7347);
    }

    #[test]
    fn native_and_rust_codecs_are_byte_exact_for_prefixes() {
        let mut state = OwnedOrthadState::identity();
        state.ensure_axis_capacity(8).unwrap();
        for prefix in 0..=80 {
            let rust = encode(&state).unwrap();
            let ffi = state.ffi_view();
            let measured = qbl_kernel::snapshot_measure(&ffi).unwrap();
            assert_eq!(measured, rust.len(), "prefix {prefix}");
            let mut native = vec![0xA5; measured];
            let written = qbl_kernel::snapshot_write(&ffi, &mut native).unwrap();
            assert_eq!(written, rust.len(), "prefix {prefix}");
            assert_eq!(native, rust, "prefix {prefix}");

            let mut target = OwnedOrthadState::identity();
            target.ensure_axis_capacity(8).unwrap();
            let status = target.with_ffi_mut(|target_ffi| {
                qbl_kernel::snapshot_read(&rust, target_ffi)
            });
            assert!(status.is_ok(), "prefix {prefix}: {status:?}");
            assert_eq!(target, state, "prefix {prefix}");

            if prefix != 80 {
                step_once(&mut state);
            }
        }
    }

    #[test]
    fn snapshot_at_45_continues_to_the_uninterrupted_64_state() {
        let baseline = run(64);
        let at_45 = run(45);
        let bytes = encode(&at_45).unwrap();
        assert_eq!(bytes.len(), 216);

        drop(at_45);
        let mut restored = decode(&bytes).unwrap();
        restored.ensure_axis_capacity(8).unwrap();
        for _ in 45..64 {
            step_once(&mut restored);
        }
        assert_eq!(restored, baseline);
    }

    #[test]
    fn every_single_byte_corruption_is_rejected() {
        let canonical = encode(&run(45)).unwrap();
        for index in 0..canonical.len() {
            let mut corrupted = canonical.clone();
            corrupted[index] ^= 1;
            assert!(decode(&corrupted).is_err(), "accepted corrupted byte {index}");
        }
        for length in 0..canonical.len() {
            assert!(decode(&canonical[..length]).is_err(), "accepted truncation {length}");
        }
    }

    #[test]
    fn spare_axis_capacity_is_not_authoritative_state() {
        let expanded = run(15);
        let compact = decode(&encode(&expanded).unwrap()).unwrap();

        assert_eq!(expanded.axis_count(), 2);
        assert_eq!(compact.axis_count(), 2);
        assert_eq!(expanded.axis_capacity(), 8);
        assert_eq!(compact.axis_capacity(), 2);
        assert_eq!(compact, expanded);
    }

    #[test]
    fn atomic_file_replace_and_process_style_resume() {
        let path = unique_path("resume");
        let first = run(15);
        save_atomic(&path, &first).unwrap();
        assert_eq!(load(&path).unwrap(), first);

        let at_45 = run(45);
        save_atomic(&path, &at_45).unwrap();
        drop(at_45);

        let mut restored = load(&path).unwrap();
        restored.ensure_axis_capacity(8).unwrap();
        for _ in 45..64 {
            step_once(&mut restored);
        }
        assert_eq!(restored, run(64));
        fs::remove_file(path).unwrap();
    }
}
