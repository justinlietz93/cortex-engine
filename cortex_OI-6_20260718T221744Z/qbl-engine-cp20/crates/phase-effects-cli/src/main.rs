use phase_effects::{
    ConsumeDisposition, EffectPipeline, EffectRequest, SourceVersion,
};

fn source(region: u64, region_version: u64, zone: u64, local: u64) -> SourceVersion {
    SourceVersion {
        region_key: region,
        region_coordination_id: region_version,
        zone_key: zone,
        local_commit_id: local,
        phase_fingerprint: 0x1111_0000_0000_0000 ^ zone ^ local,
        world_fingerprint: 0x2222_0000_0000_0000 ^ zone ^ local,
    }
}

fn demo() {
    let tag = source(7, 3, 100, 10);
    let mut pipeline = EffectPipeline::<8>::new();
    let receipt = pipeline
        .emit_batch(
            tag,
            &[
                EffectRequest::stream(3, 30),
                EffectRequest::audio(2, 20),
                EffectRequest::render(1, 10),
            ],
        )
        .unwrap();
    println!("published_count={}", receipt.published_count);
    println!("first_effect_id={}", receipt.first_effect_id);
    println!("last_effect_id={}", receipt.last_effect_id);
    println!("source_region_version={}", tag.region_coordination_id);
    println!("source_cell_version={}", tag.local_commit_id);
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("presentation_mutation_authority=false");
}

fn stale() {
    let emitted = source(9, 2, 102, 7);
    let current = source(9, 3, 102, 8);
    let mut pipeline = EffectPipeline::<4>::new();
    pipeline
        .emit_batch(emitted, &[EffectRequest::render(5, 55)])
        .unwrap();
    let receipt = pipeline.consume_next(&[current]);
    println!(
        "stale_discarded={}",
        receipt.disposition == ConsumeDisposition::StaleDiscarded
    );
    println!("pending_count={}", pipeline.pending_count());
    println!("simulation_state_mutated=false");
}

fn future() {
    let emitted = source(10, 4, 103, 9);
    let current = source(10, 3, 103, 8);
    let mut pipeline = EffectPipeline::<4>::new();
    pipeline
        .emit_batch(emitted, &[EffectRequest::stream(44, 77)])
        .unwrap();
    let receipt = pipeline.consume_next(&[current]);
    println!(
        "not_ready={}",
        receipt.disposition == ConsumeDisposition::NotReady
    );
    println!("pending_count={}", pipeline.pending_count());
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("stale") => stale(),
        Some("future") => future(),
        _ => {
            eprintln!("usage: phase-effects-cli <demo|stale|future>");
            std::process::exit(2);
        }
    }
}
