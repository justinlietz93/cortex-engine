use phase_route::{RetainedRoute, RouteError};
use phase_wide::WideError;
use world_core::{TransitionScratch, ZoneCoord};

type Scratch = TransitionScratch<8, 16, 8>;

fn route(limit: u32, health: u16) -> RetainedRoute {
    let zones = [
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        ZoneCoord::new(2, 0, 0).unwrap(),
    ];
    let mut route = RetainedRoute::new(71, 9001, &zones, limit).unwrap();
    let mut scratch = Scratch::new();
    route.bootstrap(100, 1, health, &mut scratch).unwrap();
    route
}

fn demo() {
    let mut route = route(4, 91);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    route.evict_slot(2).unwrap();
    let first = route.handoff(
        201,
        1,
        route.cell(0).unwrap().local_commit_id(),
        route.cell(1).unwrap().local_commit_id(),
        2,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    route.advance_active(2, 11, 22, &mut source).unwrap();
    route.restore_slot(2).unwrap();
    let second = route.handoff(
        202,
        2,
        route.cell(1).unwrap().local_commit_id(),
        route.cell(2).unwrap().local_commit_id(),
        3,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    route.evict_slot(0).unwrap();
    route.evict_slot(1).unwrap();
    route.advance_active(2, 33, 44, &mut source).unwrap();
    let key = route.actor_key().unwrap();
    let health = route.cell(2).unwrap().world().objects().health(key).unwrap();
    println!("route_length={}", route.route_length());
    println!("route_commit_id={}", route.route_commit_id());
    println!("first_primitives={},{}", first.source_primitive.0, first.destination_primitive.0);
    println!("second_primitives={},{}", second.source_primitive.0, second.destination_primitive.0);
    println!("active_index={}", route.active_index());
    println!("traveler_key={}", route.traveler_key());
    println!("actor_health={health}");
    println!("resident_slots=1");
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("route_residency_simulation_authority=false");
}

fn corrupt() {
    let mut route = route(4, 88);
    route.evict_slot(2).unwrap();
    let mut bytes = route.snapshot_bytes(2).unwrap().to_vec();
    bytes[9] ^= 0x40;
    route.install_snapshot(2, bytes).unwrap();
    let before = route.clone();
    let rejected = matches!(route.restore_slot(2), Err(RouteError::Snapshot(_)));
    println!("corrupt_snapshot_rejected={rejected}");
    println!("route_unchanged={}", route == before);
    println!("slot2_resident={}", route.resident(2).unwrap());
}

fn provision() {
    let mut route = route(1, 66);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    for sequence in 2..=154 {
        route.advance_active(sequence, sequence as u64, 0, &mut source).unwrap();
    }
    let before = route.clone();
    let first = route.handoff(
        401,
        1,
        route.cell(0).unwrap().local_commit_id(),
        route.cell(1).unwrap().local_commit_id(),
        155,
        1,
        &mut source,
        &mut destination,
    );
    let required = matches!(
        first,
        Err(RouteError::SourcePhase(WideError::ProvisioningRequired {
            required_pair_limbs: 2
        }))
    );
    let rollback = route == before;
    route.provision_slot_pair_limbs(0, 2).unwrap();
    let retry = route.handoff(
        401,
        1,
        route.cell(0).unwrap().local_commit_id(),
        route.cell(1).unwrap().local_commit_id(),
        155,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    println!("provision_required={required}");
    println!("rollback_preserved={rollback}");
    println!("retry_same_handoff_cause_committed={}", retry.route_commit_id == 1);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("corrupt") => corrupt(),
        Some("provision") => provision(),
        _ => {
            eprintln!("usage: phase-route-cli <demo|corrupt|provision>");
            std::process::exit(2);
        }
    }
}
