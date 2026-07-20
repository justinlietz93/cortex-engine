use phase_cell_persistence::{load, save_atomic, PersistedCell};
use std::path::Path;
use world_core::{AdmittedCauseV0, MutationIntentV0, ObjectKey, TransitionScratch, ZoneCoord};

const OBJECTS: usize = 8;
type Scratch = TransitionScratch<8, 16, OBJECTS>;

fn build(transitions: u32) -> PersistedCell {
    let mut cell = PersistedCell::new(ZoneCoord::new(0, 0, 0).expect("coord"), 4).expect("cell");
    let mut scratch = Scratch::new();
    for sequence in 0..transitions {
        let causes = [AdmittedCauseV0::external_input(sequence, 0, 0)];
        let intent = match sequence {
            0 => Some(MutationIntentV0::spawn_actor(sequence, 100, 0)),
            1 => Some(MutationIntentV0::replace_kinematics(sequence, ObjectKey(1), 65_536, 131_072, 196_608, 1, -2, 3)),
            2 => Some(MutationIntentV0::apply_health_delta(sequence, ObjectKey(1), -7)),
            _ => None,
        };
        let intents = intent.as_ref().map(std::slice::from_ref).unwrap_or(&[]);
        cell.transact(&causes, intents, &mut scratch).expect("transaction");
    }
    cell
}

fn print_cell(cell: &PersistedCell, stored_word_bytes: usize) {
    println!("zone_key={}", cell.world().zone().key.0);
    println!("local_commit_id={}", cell.local_commit_id());
    println!("A={} k={} quarter_turns={}", cell.phase().custody().domain, cell.phase().custody().local_position, cell.phase().custody().quarter_turns);
    println!("axis_count={}", cell.phase().axis_count());
    println!("object_count={}", cell.world().zone().object_count);
    println!("stored_word_bytes={stored_word_bytes}");
    println!("global_tick_present=false");
    println!("region_save_barrier=false");
}

fn parse_u32(value: Option<String>, name: &str) -> u32 {
    value.unwrap_or_else(|| panic!("missing {name}")).parse().unwrap_or_else(|_| panic!("invalid {name}"))
}

fn main() {
    let mut args = std::env::args().skip(1);
    match args.next().as_deref() {
        Some("save") => {
            let transitions = parse_u32(args.next(), "transitions");
            let path = args.next().expect("missing path");
            let cell = build(transitions);
            let receipt = save_atomic(Path::new(&path), &cell).expect("save");
            println!("snapshot_path={path}");
            println!("snapshot_bytes={}", receipt.snapshot_bytes);
            print_cell(&cell, 0);
        }
        Some("inspect") => {
            let path = args.next().expect("missing path");
            let (cell, receipt) = load(Path::new(&path)).expect("load");
            println!("snapshot_path={path}");
            println!("snapshot_bytes={}", receipt.snapshot_bytes);
            print_cell(&cell, 0);
        }
        Some("resume") => {
            let path = args.next().expect("missing path");
            let additional = parse_u32(args.next(), "additional transitions");
            let (mut cell, _) = load(Path::new(&path)).expect("load");
            let start = cell.local_commit_id() as u32;
            let mut scratch = Scratch::new();
            for sequence in start..start + additional {
                let causes = [AdmittedCauseV0::external_input(sequence, 0, 0)];
                cell.transact(&causes, &[], &mut scratch).expect("resume transaction");
            }
            println!("resumed_from={path}");
            println!("additional_transitions={additional}");
            print_cell(&cell, 0);
        }
        Some("independent") => {
            let first = build(10);
            let middle = build(30);
            let last = build(50);
            let path = std::env::temp_dir().join("qbl-cp12-independent.snap");
            save_atomic(&path, &middle).expect("save");
            let (loaded, _) = load(&path).expect("load");
            let _ = std::fs::remove_file(path);
            println!("first_local_commit_id={}", first.local_commit_id());
            println!("streamed_local_commit_id={}", loaded.local_commit_id());
            println!("last_local_commit_id={}", last.local_commit_id());
            println!("region_save_barrier=false");
            println!("global_tick_present=false");
        }
        _ => {
            eprintln!("usage: phase-cell-cli save <transitions> <path> | inspect <path> | resume <path> <additional> | independent");
            std::process::exit(2);
        }
    }
}
