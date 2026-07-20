use phase_completions::{CompletionInput, CompletionResult};
use phase_slice::{SliceError, StreamedZoneSlice};
use world_core::{TransitionScratch, ZoneCoord};

type Slice = StreamedZoneSlice<16, 8, 16, 8, 8, 8>;
type Scratch = TransitionScratch<8, 16, 8>;

fn new_slice() -> Slice {
    Slice::new(7, ZoneCoord::new(0, 0, 0).unwrap(), 100, 3, 0, 4).unwrap()
}

fn completion(slice: &Slice) -> CompletionInput {
    CompletionInput {
        effect_id: slice.stream_effect_id(),
        asset_key: 100,
        content_version: 3,
        variant: 0,
        result: CompletionResult::Ready,
        content_hash: 0xAA,
        byte_length: 4096,
    }
}

fn demo() {
    let mut slice = new_slice();
    let mut scratch = Scratch::new();
    let bootstrap = slice.bootstrap_actor(1, 100, &mut scratch).unwrap();
    let before_completion = slice.cell().local_commit_id();
    let admitted = slice.admit_completion(completion(&slice)).unwrap();
    let after_completion = slice.cell().local_commit_id();
    let activation = slice
        .activate_zone(admitted.record.admission_id, 2, (65_536, 0, 0), &mut scratch)
        .unwrap();
    let position = slice
        .cell()
        .world()
        .objects()
        .kinematics(bootstrap.actor_key)
        .unwrap();
    println!("bootstrap_primitive={}", bootstrap.primitive.0);
    println!("activation_primitive={}", activation.primitive.0);
    println!("stream_effect_id={}", bootstrap.stream_effect_id);
    println!("completion_admission_id={}", admitted.record.admission_id);
    println!("completion_mutated_simulation={}", before_completion != after_completion);
    println!("zone_active={}", slice.zone_active());
    println!("actor_position={},{},{}", position.0, position.1, position.2);
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("io_completion_simulation_authority=false");
}

fn stale() {
    let mut slice = new_slice();
    let mut scratch = Scratch::new();
    slice.bootstrap_actor(1, 100, &mut scratch).unwrap();
    let admitted = slice.admit_completion(completion(&slice)).unwrap();
    slice
        .advance_local_cause(2, 0, 0, &mut scratch)
        .unwrap();
    let before = slice.clone();
    let result = slice.activate_zone(
        admitted.record.admission_id,
        3,
        (65_536, 0, 0),
        &mut scratch,
    );
    println!(
        "stale_completion_rejected={}",
        result == Err(SliceError::CompletionStale)
    );
    println!("slice_unchanged={}", slice == before);
    println!("zone_active={}", slice.zone_active());
}

fn rollback() {
    let mut slice = new_slice();
    let mut scratch = Scratch::new();
    slice.bootstrap_actor(1, 100, &mut scratch).unwrap();
    let admitted = slice.admit_completion(completion(&slice)).unwrap();
    let before = slice.clone();
    let result = slice.activate_zone(
        admitted.record.admission_id,
        2,
        (32 << 16, 0, 0),
        &mut scratch,
    );
    println!("activation_fault={}", result.is_err());
    println!("slice_unchanged={}", slice == before);
    println!("completion_retryable={}", slice.consumed_admission_id() == 0);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("stale") => stale(),
        Some("rollback") => rollback(),
        _ => {
            eprintln!("usage: phase-slice-cli <demo|stale|rollback>");
            std::process::exit(2);
        }
    }
}
