use std::env;
use std::process::ExitCode;
use std::time::Instant;

use orthad_core::{LiftedState, Primitive, TickWorkspace};

fn fingerprint_hex(bytes: &[u8; 32]) -> String {
    let mut output = String::with_capacity(64);
    for byte in bytes {
        use std::fmt::Write as _;
        let _ = write!(output, "{byte:02x}");
    }
    output
}

fn main() -> ExitCode {
    let ticks = match env::args().nth(1) {
        Some(value) => match value.parse::<usize>() {
            Ok(parsed) => parsed,
            Err(error) => {
                eprintln!("invalid tick count: {error}");
                return ExitCode::from(2);
            }
        },
        None => 1_000,
    };

    let mut state = match LiftedState::initial() {
        Ok(value) => value,
        Err(error) => {
            eprintln!("initialization failed: {error:?}");
            return ExitCode::from(1);
        }
    };
    let mut workspace = TickWorkspace::unbounded();
    let mut b_count = 0_usize;
    let mut q_count = 0_usize;
    let mut l_count = 0_usize;
    let started = Instant::now();

    for _ in 0..ticks {
        let outcome = match state.tick(&mut workspace) {
            Ok(value) => value,
            Err(error) => {
                eprintln!("exact full-state tick failed: {error:?}");
                return ExitCode::from(1);
            }
        };
        match outcome.receipt().primitive() {
            Primitive::B => b_count += 1,
            Primitive::Q => q_count += 1,
            Primitive::L => l_count += 1,
        }
        state = outcome.into_parts().0;
    }

    let elapsed = started.elapsed().as_secs_f64();
    let canonical_bytes = match state.canonical_bytes() {
        Ok(value) => value.len(),
        Err(error) => {
            eprintln!("canonical encoding failed: {error:?}");
            return ExitCode::from(1);
        }
    };
    let hierarchy = state.primary_relation().hierarchy();
    let active_points = hierarchy.active().point_count();
    let completed_layers = hierarchy.completed_count();
    let completed_points: usize = (0..completed_layers)
        .filter_map(|index| hierarchy.layer(index))
        .map(|layer| layer.point_count())
        .sum();

    println!("{{");
    println!("  \"ticks\": {ticks},");
    println!("  \"B\": {b_count},");
    println!("  \"Q\": {q_count},");
    println!("  \"L\": {l_count},");
    println!("  \"active_points\": {active_points},");
    println!("  \"completed_layers\": {completed_layers},");
    println!("  \"completed_points\": {completed_points},");
    println!("  \"packed_word_bytes\": {},", state.xi().word().packed_bytes().len());
    println!("  \"canonical_bytes\": {canonical_bytes},");
    println!("  \"fingerprint\": \"{}\",", fingerprint_hex(state.fingerprint()));
    println!("  \"elapsed_seconds\": {elapsed:.9},");
    println!("  \"ticks_per_second\": {:.3}", ticks as f64 / elapsed);
    println!("}}");
    ExitCode::SUCCESS
}
