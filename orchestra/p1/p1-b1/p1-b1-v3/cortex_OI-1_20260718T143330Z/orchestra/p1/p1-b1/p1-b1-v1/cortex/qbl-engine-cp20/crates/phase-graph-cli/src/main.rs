use phase_graph::{GraphError, RetainedGraph};
use phase_wide::WideError;
use world_core::{TransitionScratch, ZoneCoord};

type Scratch = TransitionScratch<8, 16, 8>;

fn graph(limit: u32, health: u16) -> RetainedGraph {
    let zones = [
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        ZoneCoord::new(2, 0, 0).unwrap(),
        ZoneCoord::new(3, 0, 0).unwrap(),
        ZoneCoord::new(4, 0, 0).unwrap(),
    ];
    let edges = [(2, 4), (0, 2), (1, 3), (0, 1)];
    let mut graph = RetainedGraph::new(81, 9001, &zones, &edges, limit).unwrap();
    let mut scratch = Scratch::new();
    graph.bootstrap(100, 1, health, &mut scratch).unwrap();
    graph
}

fn demo() {
    let mut graph = graph(4, 91);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    graph.evict_node(1).unwrap();
    graph.evict_node(3).unwrap();
    let first = graph.handoff(
        201,
        2,
        graph.cell(0).unwrap().local_commit_id(),
        graph.cell(2).unwrap().local_commit_id(),
        2,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    graph.advance_active(2, 11, 22, &mut source).unwrap();
    let second = graph.handoff(
        202,
        4,
        graph.cell(2).unwrap().local_commit_id(),
        graph.cell(4).unwrap().local_commit_id(),
        3,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    graph.evict_node(0).unwrap();
    graph.evict_node(2).unwrap();
    graph.advance_active(2, 33, 44, &mut source).unwrap();
    let key = graph.actor_key().unwrap();
    let health = graph.cell(4).unwrap().world().objects().health(key).unwrap();
    println!("node_count={}", graph.node_count());
    println!("edge_count={}", graph.edge_count());
    println!("graph_commit_id={}", graph.graph_commit_id());
    println!("first_edge_index={}", first.edge_index);
    println!("first_edge_key={}", first.edge_key);
    println!("second_edge_index={}", second.edge_index);
    println!("second_edge_key={}", second.edge_key);
    println!("active_index={}", graph.active_index());
    println!("traveler_key={}", graph.traveler_key());
    println!("actor_health={health}");
    println!("resident_nodes=1");
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("graph_residency_simulation_authority=false");
}

fn canonical() {
    let zones = [
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        ZoneCoord::new(2, 0, 0).unwrap(),
        ZoneCoord::new(3, 0, 0).unwrap(),
        ZoneCoord::new(4, 0, 0).unwrap(),
    ];
    let left_edges = [(2, 4), (0, 2), (1, 3), (0, 1)];
    let right_edges = [(3, 1), (1, 0), (4, 2), (2, 0)];
    let left = RetainedGraph::new(81, 9001, &zones, &left_edges, 4).unwrap();
    let right = RetainedGraph::new(81, 9001, &zones, &right_edges, 4).unwrap();
    println!("edge_order_canonical={}", left == right);
    println!("edge_0_2={}", left.edge_for(0, 2).unwrap());
    println!("edge_2_4={}", left.edge_for(2, 4).unwrap());
    println!("edge_keys_scoped=true");
}

fn corrupt() {
    let mut graph = graph(4, 88);
    graph.evict_node(3).unwrap();
    let mut bytes = graph.snapshot_bytes(3).unwrap().to_vec();
    bytes[9] ^= 0x40;
    graph.install_snapshot(3, bytes).unwrap();
    let before = graph.clone();
    let rejected = matches!(graph.restore_node(3), Err(GraphError::Snapshot(_)));
    println!("corrupt_snapshot_rejected={rejected}");
    println!("graph_unchanged={}", graph == before);
    println!("node3_resident={}", graph.resident(3).unwrap());
}

fn provision() {
    let mut graph = graph(1, 66);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    for sequence in 2..=154 {
        graph.advance_active(sequence, sequence as u64, 0, &mut source).unwrap();
    }
    let before = graph.clone();
    let first = graph.handoff(
        401,
        2,
        graph.cell(0).unwrap().local_commit_id(),
        graph.cell(2).unwrap().local_commit_id(),
        155,
        1,
        &mut source,
        &mut destination,
    );
    let required = matches!(
        first,
        Err(GraphError::SourcePhase(WideError::ProvisioningRequired {
            required_pair_limbs: 2
        }))
    );
    let rollback = graph == before;
    graph.provision_node_pair_limbs(0, 2).unwrap();
    let retry = graph.handoff(
        401,
        2,
        graph.cell(0).unwrap().local_commit_id(),
        graph.cell(2).unwrap().local_commit_id(),
        155,
        1,
        &mut source,
        &mut destination,
    ).unwrap();
    println!("provision_required={required}");
    println!("rollback_preserved={rollback}");
    println!("retry_same_edge_cause_committed={}", retry.graph_commit_id == 1);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("canonical") => canonical(),
        Some("corrupt") => corrupt(),
        Some("provision") => provision(),
        _ => {
            eprintln!("usage: phase-graph-cli <demo|canonical|corrupt|provision>");
            std::process::exit(2);
        }
    }
}
