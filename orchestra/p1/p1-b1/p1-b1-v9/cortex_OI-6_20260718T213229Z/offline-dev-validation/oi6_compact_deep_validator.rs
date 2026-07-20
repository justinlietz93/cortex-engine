//! Independent compact validator for the accepted Orthad v22 deep oracle.
//!
//! This program intentionally lives outside `orthad-engine/`. It reproduces
//! primitive selection, layer growth, aggregate relation cardinalities, the
//! two retained word hashes, and every completed-layer checkpoint. It does not
//! stand in for the full six-component engine or claim materialized chart and
//! transfer evolution at one billion ticks.

use std::env;
use std::fs::File;
use std::io::{BufWriter, Write};
use std::process::ExitCode;
use std::time::Instant;

const A_LO: u128 = (0x170bf5efc_u128 << 64) | 0xd2c35844f742c488_u128;
const A_HI: u128 = (0x170bf5efc_u128 << 64) | 0xd2c35844f742c489_u128;
const B_LO: u128 = (0x2c1a46a0_u128 << 64) | 0x63eff5ba65eb3d4f_u128;
const B_HI: u128 = (0x2c1a46a0_u128 << 64) | 0x63eff5ba65eb3d50_u128;
const HASH_BIAS: u64 = 0x9e37_79b9_7f4a_7c15;

fn threshold(j: u64, terminal: bool) -> Option<u64> {
    if j <= 2 {
        return Some(1);
    }
    let lo = A_LO * u128::from(j) + B_LO;
    let hi = A_HI * u128::from(j) + B_HI;
    if terminal {
        let lower = u64::try_from(lo >> 96).ok()?.checked_add(1)?;
        let upper = u64::try_from((hi - 1) >> 96).ok()?.checked_add(1)?;
        (lower == upper).then_some(lower)
    } else {
        let lower = u64::try_from(lo >> 96).ok()?;
        let upper = u64::try_from((hi - 1) >> 96).ok()?;
        (lower == upper).then_some(lower)
    }
}

fn run(limit: u64, csv_path: &str, json_path: &str) -> Result<(), String> {
    if limit < 64 {
        return Err("deep validator requires at least 64 ticks".to_owned());
    }

    let csv = File::create(csv_path).map_err(|error| error.to_string())?;
    let mut csv = BufWriter::new(csv);
    writeln!(
        csv,
        "closed_A,L_tick,B_total,Q_total,layer_B,layer_Q,layer_points,carry,completed_layers,total_points,within_edges,directed_cross_placements,total_relation_entries,chart_point_entries,transfer_entries_each_direction,word_hash_a,word_hash_b"
    )
    .map_err(|error| error.to_string())?;

    let started = Instant::now();
    let mut tick = 0_u64;
    let mut b_total = 0_u64;
    let mut q_total = 0_u64;
    let mut l_total = 0_u64;
    let mut a = 0_u64;
    let mut k = 0_u64;
    let mut j = 1_u64;
    let mut positions = 6_u64;
    let mut active_points = 2_u64;
    let mut completed_points = 0_u64;
    let mut b_start = 0_u64;
    let mut q_start = 0_u64;
    let mut previous_threshold = 0_u64;
    let mut ambiguities = 0_u64;
    let mut completed_square_sum = 0_u128;
    let mut completed_mutation_residual = 0_u128;
    let mut hash_a = 1_469_598_103_934_665_603_u64;
    let mut hash_b = HASH_BIAS;
    let mut first64 = [0_u8; 64];

    while tick < limit {
        let terminal = k == positions - 1;
        let target = match threshold(j, terminal) {
            Some(value) => value,
            None => {
                ambiguities += 1;
                return Err(format!("threshold interval ambiguity at j={j}"));
            }
        };
        let completed_before = completed_points;
        let square_sum_before = completed_square_sum;
        let primitive;
        let mut closed_layer = None;

        if b_total < target {
            primitive = b'B';
            b_total += 1;
            active_points += 1;
        } else if !terminal {
            primitive = b'Q';
            q_total += 1;
            k += 1;
            j += 1;
        } else {
            primitive = b'L';
            let closed_a = a;
            let layer_b = b_total - b_start;
            let layer_q = q_total - q_start;
            let layer_points = active_points;
            let carry = if closed_a == 0 {
                None
            } else {
                Some(i64::try_from(b_total).map_err(|error| error.to_string())?
                    - 2 * i64::try_from(previous_threshold)
                        .map_err(|error| error.to_string())?)
            };
            previous_threshold = b_total;
            completed_points += active_points;
            completed_square_sum += u128::from(active_points) * u128::from(active_points);
            l_total += 1;
            a += 1;
            k = 0;
            positions = 6_u64
                .checked_shl(u32::try_from(a).map_err(|error| error.to_string())?)
                .ok_or_else(|| "phase-position shift overflow".to_owned())?;
            j = positions - 5;
            b_start = b_total;
            q_start = q_total;
            active_points = 2;
            closed_layer = Some((closed_a, layer_b, layer_q, layer_points, carry));
        }

        if primitive != b'L' {
            if completed_before != completed_points {
                completed_mutation_residual += 1;
            }
            if square_sum_before != completed_square_sum {
                completed_mutation_residual += 1;
            }
        }
        if tick < 64 {
            first64[usize::try_from(tick).map_err(|error| error.to_string())?] = primitive;
        }
        hash_a ^= u64::from(primitive);
        hash_a = hash_a.wrapping_mul(1_099_511_628_211);
        let mix = u64::from(primitive)
            .wrapping_add(HASH_BIAS)
            .wrapping_add(hash_b.wrapping_shl(6))
            .wrapping_add(hash_b >> 2);
        hash_b ^= mix;
        hash_b = hash_b.rotate_left(17);
        tick += 1;

        if let Some((closed_a, layer_b, layer_q, layer_points, carry)) = closed_layer {
            let total_points = completed_points + active_points;
            let square_sum =
                completed_square_sum + u128::from(active_points) * u128::from(active_points);
            let within = (square_sum - u128::from(total_points)) / 2;
            let cross = u128::from(total_points) * u128::from(total_points) - square_sum;
            let relation_entries = within + cross;
            write!(
                csv,
                "{closed_a},{tick},{b_total},{q_total},{layer_b},{layer_q},{layer_points},"
            )
            .map_err(|error| error.to_string())?;
            if let Some(value) = carry {
                write!(csv, "{value}").map_err(|error| error.to_string())?;
            }
            writeln!(
                csv,
                ",{l_total},{total_points},{within},{cross},{relation_entries},{total_points},{total_points},{hash_a:016x},{hash_b:016x}"
            )
            .map_err(|error| error.to_string())?;
        }
    }
    csv.flush().map_err(|error| error.to_string())?;

    let total_points = completed_points + active_points;
    let square_sum =
        completed_square_sum + u128::from(active_points) * u128::from(active_points);
    let within = (square_sum - u128::from(total_points)) / 2;
    let cross = u128::from(total_points) * u128::from(total_points) - square_sum;
    let relation_entries = within + cross;
    let first64_text = std::str::from_utf8(&first64).map_err(|error| error.to_string())?;

    let json = File::create(json_path).map_err(|error| error.to_string())?;
    let mut json = BufWriter::new(json);
    writeln!(json, "{{").map_err(|error| error.to_string())?;
    writeln!(json, "  \"A\": {a},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"B\": {b_total},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"L\": {l_total},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"Q\": {q_total},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"active_points\": {active_points},")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"chart_point_entries\": {total_points},")
        .map_err(|error| error.to_string())?;
    writeln!(
        json,
        "  \"completed_layer_mutation_residual\": \"{completed_mutation_residual}\","
    )
    .map_err(|error| error.to_string())?;
    writeln!(json, "  \"completed_points\": {completed_points},")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"directed_cross_placements\": \"{cross}\",")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"first64\": \"{first64_text}\",")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"j\": {j},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"k\": {k},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"primitive64\": \"{}\",", char::from(first64[63]))
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"threshold_ambiguities\": {ambiguities},")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"ticks\": {tick},").map_err(|error| error.to_string())?;
    writeln!(json, "  \"total_points\": {total_points},")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"total_relation_entries\": \"{relation_entries}\",")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"transfer_entries_each_direction\": {total_points},")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"within_edges\": \"{within}\",")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"word_hash_a\": \"{hash_a:016x}\",")
        .map_err(|error| error.to_string())?;
    writeln!(json, "  \"word_hash_b\": \"{hash_b:016x}\"")
        .map_err(|error| error.to_string())?;
    writeln!(json, "}}").map_err(|error| error.to_string())?;
    json.flush().map_err(|error| error.to_string())?;

    let elapsed = started.elapsed().as_secs_f64();
    eprintln!(
        "{{\"elapsed_seconds\":{elapsed:.9},\"ticks_per_second\":{:.3}}}",
        limit as f64 / elapsed
    );
    Ok(())
}

fn main() -> ExitCode {
    let arguments: Vec<String> = env::args().collect();
    if arguments.len() != 4 {
        eprintln!(
            "usage: {} TICKS L_CHECKPOINTS.csv DEEP_RUN.json",
            arguments.first().map_or("oi6_compact_deep_validator", String::as_str)
        );
        return ExitCode::from(2);
    }
    let limit = match arguments[1].parse::<u64>() {
        Ok(value) => value,
        Err(error) => {
            eprintln!("invalid tick count: {error}");
            return ExitCode::from(2);
        }
    };
    match run(limit, &arguments[2], &arguments[3]) {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("OI-6 compact validator failed: {error}");
            ExitCode::from(1)
        }
    }
}
