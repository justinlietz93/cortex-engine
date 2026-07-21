use alloc::vec::Vec;

use orthad_arithmetic::{BigInt, BigNat, GaussianRational, Sign};

use crate::sha256::sha256;
use crate::{CoreError, LiftedState};

pub(crate) const DOMAIN: &[u8] = b"CORTEX-ORTHAD-LIFTED-STATE\0";
pub(crate) const RULE_LOCK_SHA256: [u8; 32] = [
    0x23, 0x10, 0x6f, 0x22, 0xfe, 0x17, 0x6d, 0x8d,
    0x97, 0x6e, 0x37, 0xed, 0xba, 0x20, 0x9b, 0x8f,
    0x61, 0x8a, 0x04, 0x98, 0xaf, 0x5a, 0x03, 0xe7,
    0xf4, 0xfc, 0x5a, 0x08, 0xd7, 0xe8, 0x6e, 0xea,
];

pub(crate) fn canonical_fingerprint(state: &LiftedState) -> Result<[u8; 32], CoreError> {
    Ok(sha256(&canonical_bytes(state)?))
}

pub(crate) fn canonical_bytes(state: &LiftedState) -> Result<Vec<u8>, CoreError> {
    let mut output = Vec::new();
    canonical_into(state, &mut output)?;
    Ok(output)
}

pub(crate) fn canonical_fingerprint_in(
    state: &LiftedState,
    output: &mut Vec<u8>,
) -> Result<[u8; 32], CoreError> {
    canonical_into(state, output)?;
    Ok(sha256(output))
}

fn canonical_into(state: &LiftedState, output: &mut Vec<u8>) -> Result<(), CoreError> {
    output.clear();
    append(output, DOMAIN)?;
    push(output, 0x01)?;
    append(output, &RULE_LOCK_SHA256)?;
    push(output, 0x06)?;

    let mut xi = Vec::new();
    encode_nat(&mut xi, state.xi().a())?;
    encode_nat(&mut xi, state.xi().u())?;
    encode_nat(&mut xi, state.xi().v())?;
    encode_nat(&mut xi, state.xi().quarter_turns())?;
    encode_nat(&mut xi, state.xi().k())?;
    encode_nat(&mut xi, state.xi().j())?;
    encode_uleb(&mut xi, state.xi().word().len())?;
    append(&mut xi, state.xi().word().packed_bytes())?;
    encode_frame(output, 0x01, &xi)?;

    let hierarchy = state.primary_relation().hierarchy();
    let mut primary = Vec::new();
    push(&mut primary, 0x01)?;
    encode_uleb(&mut primary, hierarchy.completed_count())?;
    for layer in hierarchy.layers() {
        encode_uleb(&mut primary, layer.point_count())?;
        for index in 0..layer.point_count() {
            let point = layer
                .point(index)
                .ok_or(CoreError::InvalidState("missing canonical point"))?;
            encode_gaussian(&mut primary, point)?;
        }
    }
    encode_frame(output, 0x02, &primary)?;

    encode_frame(output, 0x03, &[0x01, 0x00])?;
    encode_frame(output, 0x04, &[0x02, 0x00])?;
    encode_frame(output, 0x05, &[0x01, 0x02, 0x03, 0x00])?;
    encode_frame(output, 0x06, &[0x02, 0x01, 0x03, 0x00])?;
    Ok(())
}

fn encode_frame(output: &mut Vec<u8>, tag: u8, payload: &[u8]) -> Result<(), CoreError> {
    push(output, tag)?;
    encode_uleb(output, payload.len())?;
    append(output, payload)
}

fn encode_gaussian(output: &mut Vec<u8>, value: &GaussianRational) -> Result<(), CoreError> {
    encode_int(output, value.real())?;
    encode_int(output, value.imaginary())?;
    encode_nat(output, value.denominator())
}

fn encode_int(output: &mut Vec<u8>, value: &BigInt) -> Result<(), CoreError> {
    let sign = match value.sign() {
        Sign::Zero => 0x00,
        Sign::Positive => 0x01,
        Sign::Negative => 0x02,
    };
    push(output, sign)?;
    encode_nat(output, value.magnitude())
}

fn encode_nat(output: &mut Vec<u8>, value: &BigNat) -> Result<(), CoreError> {
    let magnitude = value.try_to_be_bytes()?;
    encode_uleb(output, magnitude.len())?;
    append(output, &magnitude)
}

fn encode_uleb(output: &mut Vec<u8>, mut value: usize) -> Result<(), CoreError> {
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

fn push(output: &mut Vec<u8>, value: u8) -> Result<(), CoreError> {
    output
        .try_reserve_exact(1)
        .map_err(|_| CoreError::Allocation)?;
    output.push(value);
    Ok(())
}

fn append(output: &mut Vec<u8>, values: &[u8]) -> Result<(), CoreError> {
    output
        .try_reserve_exact(values.len())
        .map_err(|_| CoreError::Allocation)?;
    output.extend_from_slice(values);
    Ok(())
}
