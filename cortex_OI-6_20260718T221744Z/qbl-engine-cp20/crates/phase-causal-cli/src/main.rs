use phase_causal::{LocalWork, PairError, RegionCausalCoordinator};
use phase_world::PhaseWorldCell;
use qbl_abi::QblPrimitive;
use std::env;
use std::process::ExitCode;
use world_core::{
    AdmittedCauseV0, MutationIntentV0, ObjectKey, TransitionScratch, ZoneCoord,
};

type Cell = PhaseWorldCell<8, 8, 16>;
type Scratch = TransitionScratch<8, 32, 8>;

fn usage() {
    eprintln!("usage:");
    eprintln!("  phase-causal-cli pair-demo");
    eprintln!("  phase-causal-cli rollback");
    eprintln!("  phase-causal-cli stale");
}

fn cell(x: i32) -> Result<Cell, String> {
    let coord = ZoneCoord::new(x, 0, 0).map_err(|error| format!("{error:?}"))?;
    Cell::new(coord).map_err(|error| format!("{error:?}"))
}

fn cause(sequence: u32) -> [AdmittedCauseV0; 1] {
    [AdmittedCauseV0::external_input(sequence, 0, 0)]
}

fn primitive_name(primitive: QblPrimitive) -> &'static str {
    match primitive {
        QblPrimitive::B => "B",
        QblPrimitive::Q => "Q",
        QblPrimitive::L => "L",
        _ => "NONE",
    }
}

fn run_pair_demo() -> Result<(), String> {
    let mut coordinator = RegionCausalCoordinator::new();
    let mut left = cell(0)?;
    let mut right = cell(1)?;
    let mut left_scratch = Scratch::new();
    let mut right_scratch = Scratch::new();

    right
        .transact(&cause(0), &[], &mut right_scratch)
        .map_err(|error| format!("{error:?}"))?;

    let left_causes = cause(0);
    let right_causes = cause(1);
    let left_intents = [MutationIntentV0::spawn_actor(0, 91, 0)];
    let right_intents = [MutationIntentV0::spawn_actor(1, 73, 0)];
    let receipt = coordinator
        .transact_pair(
            &mut left,
            LocalWork::new(0, &left_causes, &left_intents),
            &mut left_scratch,
            &mut right,
            LocalWork::new(1, &right_causes, &right_intents),
            &mut right_scratch,
        )
        .map_err(|error| format!("{error:?}"))?;

    println!("coordination_commit_id={}", receipt.coordination_commit_id);
    println!("first_zone={}", receipt.first.zone.0);
    println!("first_primitive={}", primitive_name(receipt.first.primitive));
    println!("first_local_commit_id={}", receipt.first.after_local_commit_id);
    println!("second_zone={}", receipt.second.zone.0);
    println!("second_primitive={}", primitive_name(receipt.second.primitive));
    println!("second_local_commit_id={}", receipt.second.after_local_commit_id);
    println!(
        "left_actor_health={}",
        left.world().objects().health(ObjectKey(1)).unwrap_or(0)
    );
    println!(
        "right_actor_health={}",
        right.world().objects().health(ObjectKey(1)).unwrap_or(0)
    );
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    Ok(())
}

fn run_rollback() -> Result<(), String> {
    let mut coordinator = RegionCausalCoordinator::new();
    let mut left = cell(2)?;
    let mut right = cell(3)?;
    let before_left = left.clone();
    let before_right = right.clone();
    let mut left_scratch = Scratch::new();
    let mut right_scratch = Scratch::new();
    let left_causes = cause(0);
    let right_causes = cause(0);
    let left_intents = [MutationIntentV0::spawn_actor(0, 100, 0)];
    let right_intents = [MutationIntentV0::apply_health_delta(
        0,
        ObjectKey(999),
        -1,
    )];
    let result = coordinator.transact_pair(
        &mut left,
        LocalWork::new(0, &left_causes, &left_intents),
        &mut left_scratch,
        &mut right,
        LocalWork::new(0, &right_causes, &right_intents),
        &mut right_scratch,
    );
    if !matches!(result, Err(PairError::Participant { .. })) {
        return Err(format!("unexpected result: {result:?}"));
    }
    println!("pair_committed=false");
    println!("left_unchanged={}", left == before_left);
    println!("right_unchanged={}", right == before_right);
    println!(
        "coordination_commit_id={}",
        coordinator.coordination_commit_id()
    );
    Ok(())
}

fn run_stale() -> Result<(), String> {
    let mut coordinator = RegionCausalCoordinator::new();
    let mut left = cell(4)?;
    let mut right = cell(5)?;
    let before_left = left.clone();
    let before_right = right.clone();
    let mut left_scratch = Scratch::new();
    let mut right_scratch = Scratch::new();
    let left_causes = cause(0);
    let right_causes = cause(0);
    let result = coordinator.transact_pair(
        &mut left,
        LocalWork::new(1, &left_causes, &[]),
        &mut left_scratch,
        &mut right,
        LocalWork::new(0, &right_causes, &[]),
        &mut right_scratch,
    );
    if !matches!(result, Err(PairError::StaleVersion { .. })) {
        return Err(format!("unexpected result: {result:?}"));
    }
    println!("stale_version_rejected=true");
    println!("left_unchanged={}", left == before_left);
    println!("right_unchanged={}", right == before_right);
    println!(
        "coordination_commit_id={}",
        coordinator.coordination_commit_id()
    );
    Ok(())
}

fn main() -> ExitCode {
    let result = match env::args().nth(1).as_deref() {
        Some("pair-demo") => run_pair_demo(),
        Some("rollback") => run_rollback(),
        Some("stale") => run_stale(),
        _ => {
            usage();
            Err("unknown or missing command".to_owned())
        }
    };
    match result {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("error: {error}");
            ExitCode::FAILURE
        }
    }
}
