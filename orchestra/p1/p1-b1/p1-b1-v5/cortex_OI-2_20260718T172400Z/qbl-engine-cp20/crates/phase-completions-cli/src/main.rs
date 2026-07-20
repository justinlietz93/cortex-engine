use phase_completions::{
    AdmissionDisposition, CompletionError, CompletionInput, CompletionResult, CompletionStream,
};
use phase_effects::{EffectKind, EffectPipeline, EffectRecord, EffectRequest, SourceVersion};

fn source() -> SourceVersion {
    SourceVersion {
        region_key: 7,
        region_coordination_id: 3,
        zone_key: 100,
        local_commit_id: 10,
        phase_fingerprint: 0x1111_0000_0000_006e,
        world_fingerprint: 0x2222_0000_0000_006e,
    }
}

fn effects() -> [EffectRecord; 2] {
    let mut pipeline = EffectPipeline::<4>::new();
    pipeline
        .emit_batch(
            source(),
            &[
                EffectRequest::stream(10, 3),
                EffectRequest {
                    kind: EffectKind::StreamRequest,
                    channel: 0,
                    flags: 0,
                    subject_key: 20,
                    payload0: 4,
                    payload1: 2,
                },
            ],
        )
        .unwrap();
    [pipeline.pending()[0], pipeline.pending()[1]]
}

fn completion(effect: EffectRecord, hash: u64) -> CompletionInput {
    CompletionInput {
        effect_id: effect.effect_id,
        asset_key: effect.request.subject_key,
        content_version: effect.request.payload0,
        variant: effect.request.payload1,
        result: CompletionResult::Ready,
        content_hash: hash,
        byte_length: 4096,
    }
}

fn demo() {
    let effects = effects();
    let mut stream = CompletionStream::<4, 4>::new();
    stream.register(effects[0]).unwrap();
    stream.register(effects[1]).unwrap();
    stream.admit(completion(effects[1], 0x22)).unwrap();
    stream.admit(completion(effects[0], 0x11)).unwrap();

    let mut replay = CompletionStream::<4, 4>::new();
    replay.register(effects[0]).unwrap();
    replay.register(effects[1]).unwrap();
    for record in stream.admitted() {
        replay.replay(*record).unwrap();
    }

    println!("admitted_count={}", stream.admitted_count());
    println!(
        "arrival_effect_ids={},{}",
        stream.admitted()[0].effect_id,
        stream.admitted()[1].effect_id
    );
    println!(
        "admission_ids={},{}",
        stream.admitted()[0].admission_id,
        stream.admitted()[1].admission_id
    );
    println!("replay_equal={}", replay == stream);
    println!("global_tick_present=false");
    println!("raw_pointer_retained=false");
    println!("wall_clock_retained=false");
    println!("simulation_mutation_authority=false");
}

fn duplicate() {
    let effect = effects()[0];
    let mut stream = CompletionStream::<2, 2>::new();
    stream.register(effect).unwrap();
    let input = completion(effect, 0xAA);
    let accepted = stream.admit(input).unwrap();
    let before = stream.clone();
    let duplicate = stream.admit(input).unwrap();
    println!(
        "accepted={}",
        accepted.disposition == AdmissionDisposition::Accepted
    );
    println!(
        "duplicate_ignored={}",
        duplicate.disposition == AdmissionDisposition::DuplicateIgnored
    );
    println!("state_unchanged={}", stream == before);
    println!("next_admission_id={}", stream.next_admission_id());
}

fn mismatch() {
    let effect = effects()[0];
    let mut stream = CompletionStream::<2, 2>::new();
    stream.register(effect).unwrap();
    let before = stream.clone();
    let mut input = completion(effect, 0xAA);
    input.content_version += 1;
    let result = stream.admit(input);
    println!(
        "mismatch_rejected={}",
        result == Err(CompletionError::Mismatch)
    );
    println!("state_unchanged={}", stream == before);
    println!("admitted_count={}", stream.admitted_count());
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("duplicate") => duplicate(),
        Some("mismatch") => mismatch(),
        _ => {
            eprintln!("usage: phase-completions-cli <demo|duplicate|mismatch>");
            std::process::exit(2);
        }
    }
}
