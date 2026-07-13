use std::env;
use std::process::ExitCode;
use world_core::{
    AdmittedCauseV0, InertXiPort, MutationIntentV0, TransitionDisposition,
    TransitionScratch, WorldCore, XiPortStatus, ZoneCoord,
};

type DemoWorld = WorldCore<8, 16>;
type DemoScratch = TransitionScratch<8, 32, 8>;

fn usage() {
    eprintln!("usage:");
    eprintln!("  world-cli demo");
    eprintln!("  world-cli no-work");
    eprintln!("  world-cli xi-port");
}

fn cause(sequence: u32) -> [AdmittedCauseV0; 1] {
    [AdmittedCauseV0::external_input(sequence, 0, 0)]
}

fn run_demo() -> Result<(), String> {
    let coord = ZoneCoord::new(0, 0, 0).map_err(|fault| format!("{fault:?}"))?;
    let mut world = DemoWorld::new(coord).map_err(|fault| format!("{fault:?}"))?;
    let mut scratch = DemoScratch::new();

    let first = [
        MutationIntentV0::spawn_actor(0, 100, 0),
        MutationIntentV0::spawn_item(1, 7, 2, 1),
    ];
    let result = world
        .transact(&cause(0), &first, &mut scratch)
        .map_err(|error| format!("{error:?}"))?;
    let actor = world
        .objects()
        .object_key_at(0)
        .ok_or_else(|| "actor missing after spawn".to_owned())?;
    let item = world
        .objects()
        .object_key_at(1)
        .ok_or_else(|| "item missing after spawn".to_owned())?;

    let second = [
        MutationIntentV0::replace_kinematics(
            0,
            actor,
            1 << 16,
            2 << 16,
            3 << 16,
            1,
            -2,
            3,
        ),
        MutationIntentV0::apply_health_delta(1, actor, -25),
        MutationIntentV0::apply_health_delta(2, actor, 5),
    ];
    let second_result = world
        .transact(&cause(1), &second, &mut scratch)
        .map_err(|error| format!("{error:?}"))?;

    println!("world_transition_id={}", world.accepted_transition_id());
    println!("zone_key={}", world.zone().key.0);
    println!("object_count={}", world.zone().object_count);
    println!("actor_key={}", actor.0);
    println!("item_key={}", item.0);
    println!("actor_health={}", world.objects().health(actor).unwrap_or(0));
    println!("actor_kinematics={:?}", world.objects().kinematics(actor));
    println!("first_accepted_intents={}", result.accepted_intents);
    println!("second_accepted_intents={}", second_result.accepted_intents);
    println!(
        "diagnostic_fingerprint={:016x}",
        world.diagnostic_fingerprint64()
    );
    println!("xi_world_admission=NOT_YET_DERIVED");
    Ok(())
}

fn run_no_work() -> Result<(), String> {
    let coord = ZoneCoord::new(0, 0, 0).map_err(|fault| format!("{fault:?}"))?;
    let mut world = DemoWorld::new(coord).map_err(|fault| format!("{fault:?}"))?;
    let mut scratch = DemoScratch::new();
    let before = world.diagnostic_fingerprint64();
    let result = world
        .transact(&[], &[], &mut scratch)
        .map_err(|error| format!("{error:?}"))?;
    let after = world.diagnostic_fingerprint64();
    if result.disposition != TransitionDisposition::NoWork || before != after {
        return Err("no-work iteration altered authoritative state".to_owned());
    }
    println!("disposition=NO_WORK");
    println!("transition_id={}", world.accepted_transition_id());
    println!("fingerprint_unchanged=true");
    Ok(())
}

fn run_xi_port() -> Result<(), String> {
    let status = InertXiPort.evaluate();
    if status != XiPortStatus::NotDerived {
        return Err("unexpected Xi port status".to_owned());
    }
    println!("xi_world_admission=NOT_YET_DERIVED");
    println!("world_mutation_authority=false");
    Ok(())
}

fn main() -> ExitCode {
    let command = env::args().nth(1);
    let result = match command.as_deref() {
        Some("demo") => run_demo(),
        Some("no-work") => run_no_work(),
        Some("xi-port") => run_xi_port(),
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
