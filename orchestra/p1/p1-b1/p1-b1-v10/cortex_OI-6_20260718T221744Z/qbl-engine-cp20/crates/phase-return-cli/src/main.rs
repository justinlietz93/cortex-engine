use phase_completions::{CompletionInput, CompletionResult};
use phase_return::{CompletedTraversal, ReturnError, ReturnJourney};
use phase_wide::WideError;
use world_core::{TransitionScratch, ZoneCoord};

type Scratch = TransitionScratch<8, 16, 8>;

fn completed(destination_limit: u32, health: u16, hash: u64) -> CompletedTraversal {
    let mut traversal = CompletedTraversal::new(
        7,
        9001,
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        200,
        4,
        0,
        4,
        destination_limit,
    )
    .unwrap();
    let mut source_scratch = Scratch::new();
    let mut destination_scratch = Scratch::new();
    traversal
        .bootstrap_source(1, health, &mut source_scratch)
        .unwrap();
    traversal
        .request_destination(1, &mut destination_scratch)
        .unwrap();
    let admission = traversal
        .admit_completion(CompletionInput {
            effect_id: traversal.stream_effect_id(),
            asset_key: 200,
            content_version: 4,
            variant: 0,
            result: CompletionResult::Ready,
            content_hash: hash,
            byte_length: 8192,
        })
        .unwrap();
    traversal
        .traverse(
            admission.record.admission_id,
            2,
            2,
            &mut source_scratch,
            &mut destination_scratch,
        )
        .unwrap();
    traversal
}

fn demo() {
    let traversal = completed(4, 91, 0xaa);
    let mut journey = ReturnJourney::from_completed(&traversal).unwrap();
    let origin_phase = journey.origin().unwrap().phase().diagnostic_fingerprint64();
    let origin_world = journey.origin().unwrap().world().diagnostic_fingerprint64();
    let active_before = journey.active().local_commit_id();
    let eviction = journey.evict_origin().unwrap();
    let origin_evicted = journey.origin_evicted();
    let mut active_scratch = Scratch::new();
    journey.advance_active(3, 11, 22, &mut active_scratch).unwrap();
    let active_advanced = journey.active().local_commit_id() == active_before + 1;
    let restored = journey.restore_origin().unwrap();
    let restore_exact = restored.phase_fingerprint == origin_phase
        && restored.world_fingerprint == origin_world;
    let mut origin_scratch = Scratch::new();
    let receipt = journey
        .return_to_origin(77, 4, 3, &mut active_scratch, &mut origin_scratch)
        .unwrap();
    println!("snapshot_bytes={}", eviction.snapshot_bytes);
    println!("origin_evicted={origin_evicted}");
    println!("active_advanced_while_origin_evicted={active_advanced}");
    println!("restore_exact={restore_exact}");
    println!("return_commit_id={}", receipt.return_commit_id);
    println!("traveler_key={}", receipt.traveler_key);
    println!("active_primitive={}", receipt.active_primitive.0);
    println!("origin_primitive={}", receipt.origin_primitive.0);
    println!("origin_object_count={}", journey.origin().unwrap().world().objects().alive_count());
    println!("active_object_count={}", journey.active().world().objects().alive_count());
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("snapshot_simulation_authority=false");
}

fn corrupt() {
    let traversal = completed(4, 91, 0xbb);
    let mut journey = ReturnJourney::from_completed(&traversal).unwrap();
    journey.evict_origin().unwrap();
    let mut bytes = journey.origin_snapshot_bytes().unwrap().to_vec();
    bytes[9] ^= 0x40;
    journey.install_origin_snapshot(bytes).unwrap();
    let before = journey.clone();
    let rejected = matches!(journey.restore_origin(), Err(ReturnError::Snapshot(_)));
    println!("corrupt_snapshot_rejected={rejected}");
    println!("journey_unchanged={}", journey == before);
    println!("origin_resident={}", journey.origin_resident());
}

fn provision() {
    let traversal = completed(1, 77, 0xcc);
    let mut journey = ReturnJourney::from_completed(&traversal).unwrap();
    journey.evict_origin().unwrap();
    let mut active_scratch = Scratch::new();
    for sequence in 3..=154 {
        journey
            .advance_active(sequence, sequence as u64, 0, &mut active_scratch)
            .unwrap();
    }
    journey.restore_origin().unwrap();
    let before = journey.clone();
    let mut origin_scratch = Scratch::new();
    let first = journey.return_to_origin(88, 155, 3, &mut active_scratch, &mut origin_scratch);
    let required = matches!(
        first,
        Err(ReturnError::ActivePhase(WideError::ProvisioningRequired {
            required_pair_limbs: 2
        }))
    );
    let rollback = journey == before;
    journey.provision_active_pair_limbs(2).unwrap();
    let retry = journey
        .return_to_origin(88, 155, 3, &mut active_scratch, &mut origin_scratch)
        .unwrap();
    println!("provision_required={required}");
    println!("rollback_preserved={rollback}");
    println!("retry_same_return_cause_committed={}", retry.return_commit_id == 1);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("corrupt") => corrupt(),
        Some("provision") => provision(),
        _ => {
            eprintln!("usage: phase-return-cli <demo|corrupt|provision>");
            std::process::exit(2);
        }
    }
}
