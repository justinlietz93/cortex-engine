use phase_world::{PhaseWorldCell, PhaseWorldDisposition, PhaseWorldError};
use qbl_abi::{QblPrimitive, QblStatus};
use std::env;
use std::process::ExitCode;
use world_core::{AdmittedCauseV0, MutationIntentV0, ObjectKey, TransitionScratch, ZoneCoord};

type Cell = PhaseWorldCell<8, 8, 16>;
type SmallCell = PhaseWorldCell<1, 8, 16>;
type Scratch = TransitionScratch<8, 32, 8>;

fn usage() {
    eprintln!("usage:");
    eprintln!("  phase-world-cli demo");
    eprintln!("  phase-world-cli no-work");
    eprintln!("  phase-world-cli rollback");
}

fn coord(x: i32) -> Result<ZoneCoord, String> {
    ZoneCoord::new(x, 0, 0).map_err(|fault| format!("{fault:?}"))
}

fn cause(sequence: u32) -> [AdmittedCauseV0; 1] {
    [AdmittedCauseV0::external_input(sequence, 0, 0)]
}

fn run_demo() -> Result<(), String> {
    let mut fast = Cell::new(coord(0)?).map_err(|error| format!("{error:?}"))?;
    let mut slow = Cell::new(coord(1)?).map_err(|error| format!("{error:?}"))?;
    let mut fast_scratch = Scratch::new();
    let mut slow_scratch = Scratch::new();

    let spawn = [MutationIntentV0::spawn_actor(0, 100, 0)];
    let first = fast
        .transact(&cause(0), &spawn, &mut fast_scratch)
        .map_err(|error| format!("{error:?}"))?;
    for sequence in 1..6 {
        fast.transact(&cause(sequence), &[], &mut fast_scratch)
            .map_err(|error| format!("{error:?}"))?;
    }
    for sequence in 0..2 {
        slow.transact(&cause(sequence), &[], &mut slow_scratch)
            .map_err(|error| format!("{error:?}"))?;
    }

    println!("first_primitive={}", primitive_name(first.primitive));
    println!("fast_local_commit_id={}", fast.local_commit_id());
    println!("slow_local_commit_id={}", slow.local_commit_id());
    println!(
        "fast_phase=A{} k{} q=({},{})",
        fast.phase().domain(),
        fast.phase().local_position(),
        fast.phase().u(),
        fast.phase().v()
    );
    println!(
        "slow_phase=A{} k{} q=({},{})",
        slow.phase().domain(),
        slow.phase().local_position(),
        slow.phase().u(),
        slow.phase().v()
    );
    println!(
        "fast_actor_health={}",
        fast.world().objects().health(ObjectKey(1)).unwrap_or(0)
    );
    println!("global_tick_present=false");
    println!("primitive_to_gameplay_mapping=false");
    Ok(())
}

fn run_no_work() -> Result<(), String> {
    let mut cell = Cell::new(coord(0)?).map_err(|error| format!("{error:?}"))?;
    let mut scratch = Scratch::new();
    let phase_before = cell.phase().diagnostic_fingerprint64();
    let world_before = cell.world().diagnostic_fingerprint64();
    let result = cell
        .transact(&[], &[], &mut scratch)
        .map_err(|error| format!("{error:?}"))?;
    if result.disposition != PhaseWorldDisposition::NoWork
        || phase_before != cell.phase().diagnostic_fingerprint64()
        || world_before != cell.world().diagnostic_fingerprint64()
    {
        return Err("no-work altered retained state".to_owned());
    }
    println!("disposition=NO_WORK");
    println!("local_commit_id={}", cell.local_commit_id());
    println!("phase_unchanged=true");
    println!("world_unchanged=true");
    Ok(())
}

fn run_rollback() -> Result<(), String> {
    let mut cell = SmallCell::new(coord(0)?).map_err(|error| format!("{error:?}"))?;
    let mut scratch = Scratch::new();
    for sequence in 0..14 {
        cell.transact(&cause(sequence), &[], &mut scratch)
            .map_err(|error| format!("{error:?}"))?;
    }
    let phase_before = cell.phase().diagnostic_fingerprint64();
    let world_before = cell.world().diagnostic_fingerprint64();
    let result = cell.transact(&cause(14), &[], &mut scratch);
    if result != Err(PhaseWorldError::Phase(QblStatus::ORTHAD_FULL)) {
        return Err(format!("unexpected rollback result: {result:?}"));
    }
    println!("phase_status=ORTHAD_FULL");
    println!("primitive_committed=false");
    println!("phase_unchanged={}", phase_before == cell.phase().diagnostic_fingerprint64());
    println!("world_unchanged={}", world_before == cell.world().diagnostic_fingerprint64());
    println!("local_commit_id={}", cell.local_commit_id());
    Ok(())
}

fn primitive_name(primitive: QblPrimitive) -> &'static str {
    match primitive {
        QblPrimitive::B => "B",
        QblPrimitive::Q => "Q",
        QblPrimitive::L => "L",
        _ => "NONE",
    }
}

fn main() -> ExitCode {
    let result = match env::args().nth(1).as_deref() {
        Some("demo") => run_demo(),
        Some("no-work") => run_no_work(),
        Some("rollback") => run_rollback(),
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
