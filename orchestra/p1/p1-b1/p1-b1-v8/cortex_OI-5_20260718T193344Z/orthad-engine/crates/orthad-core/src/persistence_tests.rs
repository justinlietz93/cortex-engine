use alloc::vec::Vec;

use super::*;
use crate::{run_ticks, LayerRef, PointRef};

fn binding() -> CellBinding {
    CellBinding::new(
        0x4000_0300_0000_0000,
        103,
        0x1122,
        0x3344,
    )
}

fn run(ticks: usize) -> LiftedState {
    run_ticks(
        LiftedState::initial().unwrap(),
        ticks,
        &mut TickWorkspace::unbounded(),
    )
    .unwrap()
    .into_parts()
    .0
}

#[test]
fn snapshot_golden_roundtrips_are_locked() {
    let checkpoints = [
        (0, 266, "d9330212f7f99668e19cd66a02621d7f0239b794ed895118fa3b086a5a5e237c"),
        (15, 355, "9b8c0580451f1c1b493800e086c7fa7ba907ad0acd448de685753c5e9c70b7ca"),
        (45, 562, "fd2dff3931d8af43c11cd187f6971e4fb4ef1ae377c102e26617cf2211060cb5"),
        (103, 1184, "4fca7559caac273f65a99435b6fcd2f247de9d455bfa2c031621d295ffe5be12"),
    ];
    for (tick, expected_bytes, expected_sha256) in checkpoints {
        let state = run(tick);
        let (snapshot, receipt) = encode_snapshot(&state, binding()).unwrap();
        assert_eq!(snapshot.len(), expected_bytes);
        assert_eq!(sha256(&snapshot), hex_digest(expected_sha256));
        assert_eq!(receipt.snapshot_bytes(), expected_bytes);
        assert_eq!(receipt.state_version(), state.version());
        assert_eq!(receipt.state_fingerprint(), state.fingerprint());

        let restored = decode_snapshot(&snapshot, binding()).unwrap();
        assert_eq!(restored.state(), &state);
        assert_eq!(restored.receipt(), &receipt);
        assert_eq!(restored.state().canonical_bytes().unwrap(), state.canonical_bytes().unwrap());
    }
}

#[test]
fn destroy_load_continue_matches_uninterrupted_execution() {
    let state = run(45);
    let (snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let restored = decode_snapshot(&snapshot, binding()).unwrap().into_parts().0;
    let continued = run_ticks(restored, 58, &mut TickWorkspace::unbounded())
        .unwrap()
        .into_parts()
        .0;
    assert_eq!(continued, run(103));
}

#[test]
fn restore_preserves_every_exact_query_surface() {
    let state = run(45);
    let (snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let restored = decode_snapshot(&snapshot, binding()).unwrap().into_parts().0;

    assert_eq!(restored.layer_summary().unwrap(), state.layer_summary().unwrap());
    for layer in 0..=state.primary_relation().hierarchy().completed_count() {
        let layer_ref = LayerRef::new(layer);
        let count = state.point_count(layer_ref).unwrap().into_value();
        assert_eq!(restored.point_count(layer_ref).unwrap().into_value(), count);
        for point in 0..count {
            let reference = PointRef::new(layer, point);
            assert_eq!(restored.primary_point(reference).unwrap(), state.primary_point(reference).unwrap());
            assert_eq!(restored.plus_chart_image(reference).unwrap(), state.plus_chart_image(reference).unwrap());
            assert_eq!(restored.minus_chart_image(reference).unwrap(), state.minus_chart_image(reference).unwrap());
        }
    }
}

#[test]
fn corrupt_and_cross_cell_snapshots_fail_closed() {
    let state = run(45);
    let (snapshot, _) = encode_snapshot(&state, binding()).unwrap();

    let wrong = CellBinding::new(7, 103, 0x1122, 0x3344);
    assert_eq!(decode_snapshot(&snapshot, wrong).unwrap_err(), SnapshotError::WrongCell);

    let mut checksum = snapshot.clone();
    checksum[0] ^= 1;
    assert_eq!(decode_snapshot(&checksum, binding()).unwrap_err(), SnapshotError::InvalidChecksum);

    let mut magic = snapshot.clone();
    magic[0] ^= 1;
    rewrite_outer_checksum(&mut magic);
    assert_eq!(decode_snapshot(&magic, binding()).unwrap_err(), SnapshotError::InvalidMagic);

    let mut rule = snapshot.clone();
    rule[SNAPSHOT_MAGIC.len() + 1] ^= 1;
    rewrite_outer_checksum(&mut rule);
    assert_eq!(decode_snapshot(&rule, binding()).unwrap_err(), SnapshotError::WrongRuleLock);

    assert!(decode_snapshot(&snapshot[..snapshot.len() - 1], binding()).is_err());
    let mut trailing = snapshot.clone();
    trailing.push(0);
    assert!(decode_snapshot(&trailing, binding()).is_err());
}

#[test]
fn malformed_versions_lengths_fingerprints_and_components_are_rejected() {
    let state = run(0);
    let (snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let (version_natural, canonical_length_field) = outer_scalar_offsets(&snapshot);
    let (canonical_start, canonical_length, fingerprint_start) = snapshot_layout(&snapshot);

    let mut format = snapshot.clone();
    format[SNAPSHOT_MAGIC.len()] = 2;
    rewrite_outer_checksum(&mut format);
    assert_eq!(
        decode_snapshot(&format, binding()).unwrap_err(),
        SnapshotError::UnsupportedVersion
    );

    let mut fingerprint = snapshot.clone();
    fingerprint[fingerprint_start] ^= 1;
    rewrite_outer_checksum(&mut fingerprint);
    assert_eq!(
        decode_snapshot(&fingerprint, binding()).unwrap_err(),
        SnapshotError::InvalidFingerprint
    );

    let mut nonminimal_version = snapshot.clone();
    assert_eq!(nonminimal_version[version_natural], 0);
    nonminimal_version[version_natural] = 0x80;
    nonminimal_version.insert(version_natural + 1, 0);
    rewrite_outer_checksum(&mut nonminimal_version);
    assert_eq!(
        decode_snapshot(&nonminimal_version, binding()).unwrap_err(),
        SnapshotError::NonCanonical
    );

    let mut nonminimal_length = snapshot.clone();
    assert!(nonminimal_length[canonical_length_field] < 0x80);
    nonminimal_length[canonical_length_field] |= 0x80;
    nonminimal_length.insert(canonical_length_field + 1, 0);
    rewrite_outer_checksum(&mut nonminimal_length);
    assert_eq!(
        decode_snapshot(&nonminimal_length, binding()).unwrap_err(),
        SnapshotError::NonCanonical
    );

    let canonical = &snapshot[canonical_start..canonical_start + canonical_length];
    let descriptor = canonical
        .windows(8)
        .position(|window| window == [0x03, 0x02, 0x01, 0x00, 0x04, 0x02, 0x02, 0x00])
        .unwrap();
    let mut component = snapshot.clone();
    component[canonical_start + descriptor + 2] = 0x02;
    rewrite_state_fingerprint_and_checksum(
        &mut component,
        canonical_start,
        canonical_length,
        fingerprint_start,
    );
    assert_eq!(
        decode_snapshot(&component, binding()).unwrap_err(),
        SnapshotError::NonCanonical
    );
}

#[test]
fn recomputed_hashes_cannot_admit_semantic_word_corruption() {
    let state = run(1);
    let (mut snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let (canonical_start, canonical_length, fingerprint_start) = snapshot_layout(&snapshot);
    let packed = packed_word_offset(
        &snapshot[canonical_start..canonical_start + canonical_length],
    );
    snapshot[canonical_start + packed] = 0x02;
    rewrite_state_fingerprint_and_checksum(
        &mut snapshot,
        canonical_start,
        canonical_length,
        fingerprint_start,
    );
    assert_eq!(
        decode_snapshot(&snapshot, binding()).unwrap_err(),
        SnapshotError::Core(CoreError::InvalidState(
            "retained word disagrees with self-emitted recurrence"
        ))
    );
}

#[test]
fn dirty_word_padding_is_rejected_even_after_rehash() {
    let state = run(1);
    let (mut snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let (canonical_start, canonical_length, fingerprint_start) = snapshot_layout(&snapshot);
    let packed = packed_word_offset(
        &snapshot[canonical_start..canonical_start + canonical_length],
    );
    snapshot[canonical_start + packed] |= 0x04;
    rewrite_state_fingerprint_and_checksum(
        &mut snapshot,
        canonical_start,
        canonical_length,
        fingerprint_start,
    );
    assert_eq!(
        decode_snapshot(&snapshot, binding()).unwrap_err(),
        SnapshotError::Core(CoreError::InvalidWord)
    );
}

#[test]
fn cp12_prefix_is_unchanged_and_legacy_only_is_explicit() {
    let legacy = fake_cp12(binding());
    let bare = split_cp12_snapshot(&legacy, binding()).unwrap();
    assert!(bare.is_legacy_only());
    assert_eq!(bare.legacy_bytes(), legacy);

    let state = run(45);
    let (combined, receipt) = extend_cp12_snapshot(&legacy, binding(), &state).unwrap();
    assert_eq!(&combined[..legacy.len()], legacy);
    let split = split_cp12_snapshot(&combined, binding()).unwrap();
    assert!(!split.is_legacy_only());
    assert_eq!(split.legacy_bytes(), legacy);
    assert_eq!(split.restored().unwrap().state(), &state);
    assert_eq!(split.restored().unwrap().receipt(), &receipt);

    let wrong_zone = CellBinding::new(9, 103, 0x1122, 0x3344);
    assert_eq!(
        split_cp12_snapshot(&combined, wrong_zone).unwrap_err(),
        SnapshotError::WrongCell
    );
}

#[test]
fn residency_evict_restore_executes_no_tick() {
    let state = run(45);
    let version = state.version().try_clone().unwrap();
    let fingerprint = *state.fingerprint();
    let canonical = state.canonical_bytes().unwrap();
    let mut residency = LiftedResidency::new(binding(), state).unwrap();

    let receipt_version = residency.evict().unwrap().state_version().try_clone().unwrap();
    assert_eq!(receipt_version, version);
    assert!(!residency.is_resident());
    assert_eq!(
        residency.tick(&mut TickWorkspace::unbounded()).unwrap_err(),
        SnapshotError::NotResident
    );

    let restored = residency.restore().unwrap();
    assert_eq!(restored.version(), &version);
    assert_eq!(restored.fingerprint(), &fingerprint);
    assert_eq!(restored.canonical_bytes().unwrap(), canonical);
    assert!(residency.is_resident());
    assert!(residency.snapshot_bytes().is_none());
}

#[test]
fn corrupt_restore_is_atomic_and_retry_succeeds() {
    let mut residency = LiftedResidency::new(binding(), run(15)).unwrap();
    residency.evict().unwrap();
    let good = residency.snapshot_bytes().unwrap().to_vec();
    let mut corrupt = good.clone();
    corrupt[0] ^= 1;
    residency.install_snapshot(corrupt).unwrap();
    assert_eq!(residency.restore().unwrap_err(), SnapshotError::InvalidChecksum);
    assert!(!residency.is_resident());
    assert!(residency.snapshot_bytes().is_some());

    residency.install_snapshot(good).unwrap();
    assert_eq!(residency.restore().unwrap().version(), &nat(15));
}

#[test]
fn independent_residency_does_not_create_shared_cadence() {
    let first_binding = binding();
    let second_binding = CellBinding::new(0x4000_0400_0000_0000, 103, 0x5566, 0x7788);
    let mut first = LiftedResidency::new(first_binding, run(15)).unwrap();
    let mut second = LiftedResidency::new(second_binding, run(15)).unwrap();
    let first_fingerprint = *first.state().unwrap().fingerprint();
    first.evict().unwrap();

    assert_eq!(second.tick(&mut TickWorkspace::unbounded()).unwrap().after_version(), &nat(16));
    assert_eq!(second.tick(&mut TickWorkspace::unbounded()).unwrap().after_version(), &nat(17));
    assert_eq!(first.restore().unwrap().version(), &nat(15));
    assert_eq!(first.state().unwrap().fingerprint(), &first_fingerprint);
    assert_eq!(second.state().unwrap().version(), &nat(17));
}

#[test]
fn cold_snapshot_constructor_validates_before_publication() {
    let state = run(15);
    let (snapshot, _) = encode_snapshot(&state, binding()).unwrap();
    let mut cold = LiftedResidency::from_snapshot(binding(), snapshot);
    assert!(!cold.is_resident());
    assert_eq!(cold.restore().unwrap(), &state);
}

fn snapshot_layout(snapshot: &[u8]) -> (usize, usize, usize) {
    let payload_length = snapshot.len() - CHECKSUM_BYTES;
    let mut cursor = Cursor::new(&snapshot[..payload_length]);
    cursor.expect_outer(SNAPSHOT_MAGIC).unwrap();
    assert_eq!(cursor.byte().unwrap(), SNAPSHOT_VERSION);
    cursor.take(RULE_LOCK_SHA256.len()).unwrap();
    assert_eq!(cursor.byte().unwrap(), BINDING_VERSION);
    cursor.take(32).unwrap();
    cursor.nat().unwrap();
    let canonical_length = cursor.uleb().unwrap();
    let canonical_start = cursor.position;
    cursor.take(canonical_length).unwrap();
    let fingerprint_start = cursor.position;
    (canonical_start, canonical_length, fingerprint_start)
}

fn outer_scalar_offsets(snapshot: &[u8]) -> (usize, usize) {
    let payload_length = snapshot.len() - CHECKSUM_BYTES;
    let mut cursor = Cursor::new(&snapshot[..payload_length]);
    cursor.expect_outer(SNAPSHOT_MAGIC).unwrap();
    cursor.byte().unwrap();
    cursor.take(RULE_LOCK_SHA256.len()).unwrap();
    cursor.byte().unwrap();
    cursor.take(32).unwrap();
    let version_natural = cursor.position;
    cursor.nat().unwrap();
    let canonical_length = cursor.position;
    (version_natural, canonical_length)
}

fn packed_word_offset(canonical: &[u8]) -> usize {
    let mut cursor = Cursor::new(canonical);
    cursor.expect_canonical(DOMAIN).unwrap();
    cursor.byte().unwrap();
    cursor.take(RULE_LOCK_SHA256.len()).unwrap();
    cursor.byte().unwrap();
    assert_eq!(cursor.byte().unwrap(), 0x01);
    let xi_length = cursor.uleb().unwrap();
    let xi_start = cursor.position;
    let mut xi = Cursor::new(cursor.take(xi_length).unwrap());
    for _ in 0..6 {
        xi.nat().unwrap();
    }
    assert_eq!(xi.uleb().unwrap(), 1);
    xi_start + xi.position
}

fn rewrite_state_fingerprint_and_checksum(
    snapshot: &mut [u8],
    canonical_start: usize,
    canonical_length: usize,
    fingerprint_start: usize,
) {
    let fingerprint = sha256(
        &snapshot[canonical_start..canonical_start + canonical_length],
    );
    snapshot[fingerprint_start..fingerprint_start + 32].copy_from_slice(&fingerprint);
    rewrite_outer_checksum(snapshot);
}

fn rewrite_outer_checksum(snapshot: &mut [u8]) {
    let payload_length = snapshot.len() - CHECKSUM_BYTES;
    let checksum = sha256(&snapshot[..payload_length]);
    snapshot[payload_length..].copy_from_slice(&checksum);
}

fn fake_cp12(binding: CellBinding) -> Vec<u8> {
    let size = 224_usize;
    let world_offset = 160_usize;
    let mut bytes = Vec::new();
    bytes.resize(size, 0);
    bytes[..8].copy_from_slice(CP12_MAGIC);
    bytes[8..12].copy_from_slice(&CP12_VERSION.to_le_bytes());
    bytes[12..16].copy_from_slice(&(CP12_HEADER_BYTES as u32).to_le_bytes());
    bytes[16..24].copy_from_slice(&(size as u64).to_le_bytes());
    bytes[144..152].copy_from_slice(&(world_offset as u64).to_le_bytes());
    bytes[world_offset..world_offset + 8]
        .copy_from_slice(&binding.local_commit_id().to_le_bytes());
    bytes[world_offset + 16..world_offset + 24]
        .copy_from_slice(&binding.zone_key().to_le_bytes());
    bytes
}

fn nat(value: u64) -> BigNat {
    BigNat::try_from_u64(value).unwrap()
}

fn hex_digest(text: &str) -> [u8; 32] {
    let bytes = text.as_bytes();
    assert_eq!(bytes.len(), 64);
    let mut output = [0_u8; 32];
    for index in 0..32 {
        output[index] = (nibble(bytes[index * 2]) << 4) | nibble(bytes[index * 2 + 1]);
    }
    output
}

fn nibble(value: u8) -> u8 {
    match value {
        b'0'..=b'9' => value - b'0',
        b'a'..=b'f' => value - b'a' + 10,
        _ => panic!("invalid hex"),
    }
}
