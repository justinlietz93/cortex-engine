use phase_region::{FrontierWork, PhaseRegion};
use phase_world::PhaseWorldCell;
use qbl_abi::QblPrimitive;
use world_core::{
    AdmittedCauseV0, MutationIntentV0, ObjectKey, TransitionScratch, ZoneCoord,
};

const CELLS: usize = 5;
type Cell = PhaseWorldCell<8, 8, 16>;
type Region = PhaseRegion<CELLS, 8, 8, 16>;
type Scratch = TransitionScratch<8, 32, 8>;

fn cell(x: i32) -> Cell {
    Cell::new(ZoneCoord::new(x, 0, 0).expect("valid demo coordinate"))
        .expect("valid demo cell")
}

fn region() -> Region {
    Region::new([cell(0), cell(1), cell(2), cell(3), cell(4)])
        .expect("valid demo region")
}

fn scratches() -> [Scratch; CELLS] {
    core::array::from_fn(|_| Scratch::new())
}

fn cause(sequence: u32) -> [AdmittedCauseV0; 1] {
    [AdmittedCauseV0::external_input(sequence, 0, 0)]
}

fn advance(region: &mut Region, scratch: &mut [Scratch; CELLS], slot: usize, count: u32) {
    for sequence in 0..count {
        region
            .cell_mut(slot)
            .expect("valid slot")
            .transact(&cause(sequence), &[], &mut scratch[slot])
            .expect("setup transition");
    }
}

fn primitive_name(primitive: QblPrimitive) -> &'static str {
    match primitive {
        QblPrimitive::B => "B",
        QblPrimitive::Q => "Q",
        QblPrimitive::L => "L",
        _ => "NONE",
    }
}

fn region_demo() {
    let mut region = region();
    let mut scratch = scratches();
    advance(&mut region, &mut scratch, 1, 1);
    advance(&mut region, &mut scratch, 2, 3);
    advance(&mut region, &mut scratch, 3, 14);

    let c0 = cause(100);
    let c1 = cause(101);
    let c2 = cause(102);
    let c3 = cause(103);
    let i0 = [MutationIntentV0::spawn_actor(100, 61, 0)];
    let i1 = [MutationIntentV0::spawn_actor(101, 62, 0)];
    let i2 = [MutationIntentV0::spawn_actor(102, 63, 0)];
    let i3 = [MutationIntentV0::spawn_actor(103, 64, 0)];
    let work = [
        FrontierWork::new(3, 14, &c3, &i3),
        FrontierWork::new(0, 0, &c0, &i0),
        FrontierWork::new(2, 3, &c2, &i2),
        FrontierWork::new(1, 1, &c1, &i1),
    ];
    let receipt = region
        .transact_frontier(&work, &mut scratch)
        .expect("regional commit");

    println!("coordination_commit_id={}", receipt.coordination_commit_id);
    println!("participant_count={}", receipt.participant_count);
    for participant in &receipt.participants[..receipt.participant_count] {
        println!(
            "slot={} zone={} primitive={} local_commit_id={}",
            participant.slot,
            participant.zone.0,
            primitive_name(participant.primitive),
            participant.after_local_commit_id
        );
    }
    println!(
        "healths={},{},{},{}",
        region.cell(0).unwrap().world().objects().health(ObjectKey(1)).unwrap(),
        region.cell(1).unwrap().world().objects().health(ObjectKey(1)).unwrap(),
        region.cell(2).unwrap().world().objects().health(ObjectKey(1)).unwrap(),
        region.cell(3).unwrap().world().objects().health(ObjectKey(1)).unwrap(),
    );
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
}

fn rollback_demo() {
    let mut region = region();
    let before = region.clone();
    let mut scratch = scratches();
    let c0 = cause(0);
    let c1 = cause(1);
    let c2 = cause(2);
    let valid0 = [MutationIntentV0::spawn_actor(0, 100, 0)];
    let valid1 = [MutationIntentV0::spawn_actor(1, 100, 0)];
    let invalid = [MutationIntentV0::apply_health_delta(2, ObjectKey(999), -1)];
    let work = [
        FrontierWork::new(0, 0, &c0, &valid0),
        FrontierWork::new(1, 0, &c1, &valid1),
        FrontierWork::new(2, 0, &c2, &invalid),
    ];
    let committed = region.transact_frontier(&work, &mut scratch).is_ok();
    println!("frontier_committed={committed}");
    println!("region_unchanged={}", region == before);
    println!("coordination_commit_id={}", region.coordination_commit_id());
}

fn disjoint_demo() {
    let base = region();
    let mut first = base.clone();
    let mut second = base;
    let mut first_scratch = scratches();
    let mut second_scratch = scratches();
    let c0 = cause(0);
    let c1 = cause(1);
    let c2 = cause(2);
    let c3 = cause(3);
    let left = [
        FrontierWork::new(0, 0, &c0, &[]),
        FrontierWork::new(1, 0, &c1, &[]),
    ];
    let right = [
        FrontierWork::new(2, 0, &c2, &[]),
        FrontierWork::new(3, 0, &c3, &[]),
    ];

    first
        .transact_frontier(&left, &mut first_scratch)
        .expect("left frontier");
    first
        .transact_frontier(&right, &mut first_scratch)
        .expect("right frontier");
    second
        .transact_frontier(&right, &mut second_scratch)
        .expect("right frontier");
    second
        .transact_frontier(&left, &mut second_scratch)
        .expect("left frontier");

    println!("disjoint_frontiers_commute={}", first == second);
    println!("coordination_commit_id={}", first.coordination_commit_id());
    println!("inactive_slot_commit_id={}", first.cell(4).unwrap().local_commit_id());
}

fn usage() -> ! {
    eprintln!("usage: phase-region-cli <region-demo|rollback|disjoint>");
    std::process::exit(2)
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("region-demo") => region_demo(),
        Some("rollback") => rollback_demo(),
        Some("disjoint") => disjoint_demo(),
        _ => usage(),
    }
}
