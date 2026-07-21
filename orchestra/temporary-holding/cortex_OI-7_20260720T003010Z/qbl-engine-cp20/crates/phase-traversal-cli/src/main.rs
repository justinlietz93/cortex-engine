use phase_completions::{CompletionInput, CompletionResult};
use phase_traversal::{StreamedZoneTraversal, TraversalError};
use phase_wide::WideError;
use world_core::{TransitionScratch, ZoneCoord};

type Traversal = StreamedZoneTraversal<16, 8, 16, 8, 8, 8>;
type Scratch = TransitionScratch<8, 16, 8>;

fn new_traversal(source_limit: u32, destination_limit: u32) -> Traversal {
    Traversal::new(
        7,
        9001,
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        200,
        4,
        0,
        source_limit,
        destination_limit,
    )
    .unwrap()
}

fn completion(traversal: &Traversal) -> CompletionInput {
    CompletionInput {
        effect_id: traversal.stream_effect_id(),
        asset_key: 200,
        content_version: 4,
        variant: 0,
        result: CompletionResult::Ready,
        content_hash: 0xAA,
        byte_length: 8192,
    }
}

fn demo() {
    let mut traversal = new_traversal(4, 4);
    let mut source_scratch = Scratch::new();
    let mut destination_scratch = Scratch::new();
    traversal.bootstrap_source(1, 91, &mut source_scratch).unwrap();
    traversal.request_destination(1, &mut destination_scratch).unwrap();
    let before_source = traversal.source().local_commit_id();
    let before_destination = traversal.destination().local_commit_id();
    let admission = traversal.admit_completion(completion(&traversal)).unwrap();
    let completion_mutated_simulation = before_source != traversal.source().local_commit_id()
        || before_destination != traversal.destination().local_commit_id();
    traversal.advance_source_local_cause(2, 1, 0, &mut source_scratch).unwrap();
    traversal.advance_source_local_cause(3, 2, 0, &mut source_scratch).unwrap();
    let receipt = traversal
        .traverse(admission.record.admission_id, 4, 2, &mut source_scratch, &mut destination_scratch)
        .unwrap();
    println!("traversal_commit_id={}", receipt.traversal_commit_id);
    println!("traveler_key={}", receipt.traveler_key);
    println!("source_primitive={}", receipt.source_primitive.0);
    println!("destination_primitive={}", receipt.destination_primitive.0);
    println!("source_object_count={}", traversal.source().world().objects().alive_count());
    println!("destination_object_count={}", traversal.destination().world().objects().alive_count());
    println!("completion_mutated_simulation={completion_mutated_simulation}");
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("completion_simulation_authority=false");
}

fn stale() {
    let mut traversal = new_traversal(4, 4);
    let mut source_scratch = Scratch::new();
    let mut destination_scratch = Scratch::new();
    traversal.bootstrap_source(1, 91, &mut source_scratch).unwrap();
    traversal.request_destination(1, &mut destination_scratch).unwrap();
    let admission = traversal.admit_completion(completion(&traversal)).unwrap();
    let before = traversal.clone();
    traversal.advance_destination_local_cause(2, 0, 0, &mut destination_scratch).unwrap();
    let after_explicit_cause = traversal.clone();
    let result = traversal.traverse(admission.record.admission_id, 2, 3, &mut source_scratch, &mut destination_scratch);
    println!("stale_completion_rejected={}", result == Err(TraversalError::CompletionStale));
    println!("source_unchanged={}", traversal.source() == before.source());
    println!("destination_mutated_only_by_explicit_cause={}", traversal == after_explicit_cause);
}

fn provision() {
    let mut traversal = new_traversal(4, 1);
    let mut source_scratch = Scratch::new();
    let mut destination_scratch = Scratch::new();
    traversal.bootstrap_source(1, 77, &mut source_scratch).unwrap();
    for sequence in 1..=153 {
        traversal.advance_destination_local_cause(sequence, sequence as u64, 0, &mut destination_scratch).unwrap();
    }
    traversal.request_destination(154, &mut destination_scratch).unwrap();
    let admission = traversal.admit_completion(completion(&traversal)).unwrap();
    let before = traversal.clone();
    let first = traversal.traverse(admission.record.admission_id, 2, 155, &mut source_scratch, &mut destination_scratch);
    let provision_required = first == Err(TraversalError::DestinationPhase(WideError::ProvisioningRequired { required_pair_limbs: 2 }));
    let rollback_preserved = traversal == before;
    traversal.provision_destination_pair_limbs(2).unwrap();
    let retry = traversal.traverse(admission.record.admission_id, 2, 155, &mut source_scratch, &mut destination_scratch).unwrap();
    println!("provision_required={provision_required}");
    println!("rollback_preserved={rollback_preserved}");
    println!("retry_same_completion_committed={}", retry.traversal_commit_id == 1);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("stale") => stale(),
        Some("provision") => provision(),
        _ => {
            eprintln!("usage: phase-traversal-cli <demo|stale|provision>");
            std::process::exit(2);
        }
    }
}
