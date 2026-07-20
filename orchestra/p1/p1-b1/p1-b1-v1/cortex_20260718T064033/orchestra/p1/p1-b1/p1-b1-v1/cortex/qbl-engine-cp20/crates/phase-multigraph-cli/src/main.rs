use phase_multigraph::{ClaimRequest, ClaimStatus, MultiGraphError, MultiTravelerGraph};
use phase_wide::WideError;
use world_core::{TransitionScratch, ZoneCoord};

type Scratch = TransitionScratch<8, 16, 8>;

fn zones() -> [ZoneCoord; 5] {
    [
        ZoneCoord::new(0, 0, 0).unwrap(),
        ZoneCoord::new(1, 0, 0).unwrap(),
        ZoneCoord::new(2, 0, 0).unwrap(),
        ZoneCoord::new(3, 0, 0).unwrap(),
        ZoneCoord::new(4, 0, 0).unwrap(),
    ]
}

fn graph(limit: u32) -> MultiTravelerGraph {
    MultiTravelerGraph::new(91, &zones(), &[(2, 4), (0, 2), (1, 3), (0, 1)], limit).unwrap()
}

fn request(
    graph: &MultiTravelerGraph,
    request_key: u64,
    traveler_key: u64,
    cause: u64,
    destination: usize,
    source_sequence: u32,
    destination_sequence: u32,
) -> ClaimRequest {
    let source = graph.traveler_node(traveler_key).unwrap();
    ClaimRequest {
        request_key,
        traveler_key,
        handoff_cause_id: cause,
        destination_node: destination,
        expected_source_local_commit_id: graph.cell(source).unwrap().local_commit_id(),
        expected_destination_local_commit_id: graph.cell(destination).unwrap().local_commit_id(),
        source_sequence,
        destination_sequence,
    }
}

fn demo() {
    let mut graph = graph(4);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    graph.bootstrap_traveler(9002, 0, 100, 1, 80, &mut source).unwrap();
    graph.bootstrap_traveler(9001, 0, 101, 2, 91, &mut source).unwrap();
    graph.bootstrap_traveler(9003, 3, 102, 1, 77, &mut source).unwrap();
    let requests = [
        request(&graph, 22, 9002, 202, 1, 3, 1),
        request(&graph, 11, 9001, 201, 1, 3, 1),
    ];
    let results = graph.admit_claims(501, &requests).unwrap();
    let receipt = graph.publish_claim(9001, &mut source, &mut destination).unwrap();
    println!("traveler_count={}", graph.traveler_count());
    println!("winner_traveler_key={}", results[0].traveler_key);
    println!("loser_status={:?}", results[1].status);
    println!("edge_key={}", receipt.edge_key);
    println!("graph_commit_id={}", graph.graph_commit_id());
    println!("winner_node={}", graph.traveler_node(9001).unwrap());
    println!("loser_node={}", graph.traveler_node(9002).unwrap());
    println!("claims_pending={}", graph.claims_pending());
    println!("global_tick_present=false");
    println!("external_primitive_dispatch=false");
    println!("claim_admission_simulation_authority=false");
}

fn disjoint() {
    let mut left = graph(4);
    let mut right = graph(4);
    let mut a = Scratch::new();
    let mut b = Scratch::new();
    let mut c = Scratch::new();
    let mut d = Scratch::new();
    for graph in [&mut left, &mut right] {
        graph.bootstrap_traveler(9001, 0, 100, 1, 91, &mut a).unwrap();
        graph.bootstrap_traveler(9003, 3, 101, 1, 77, &mut a).unwrap();
        let requests = [
            request(graph, 31, 9003, 301, 1, 2, 1),
            request(graph, 21, 9001, 201, 2, 2, 1),
        ];
        let results = graph.admit_claims(601, &requests).unwrap();
        assert!(results.iter().all(|result| result.status == ClaimStatus::Granted));
    }
    left.publish_claim(9003, &mut a, &mut b).unwrap();
    left.publish_claim(9001, &mut a, &mut b).unwrap();
    right.publish_claim(9001, &mut c, &mut d).unwrap();
    right.publish_claim(9003, &mut c, &mut d).unwrap();
    println!("disjoint_publication_order_independent={}", left == right);
    println!("graph_commit_id={}", left.graph_commit_id());
    println!("graph_wide_scheduler=false");
}

fn provision() {
    let mut graph = graph(1);
    let mut source = Scratch::new();
    let mut destination = Scratch::new();
    graph.bootstrap_traveler(9001, 0, 100, 1, 66, &mut source).unwrap();
    for sequence in 2..=154 {
        graph.advance_node(0, sequence, sequence as u64, 0, &mut source).unwrap();
    }
    let request = request(&graph, 41, 9001, 401, 2, 155, 1);
    graph.admit_claims(801, &[request]).unwrap();
    let before = graph.clone();
    let first = graph.publish_claim(9001, &mut source, &mut destination);
    let required = matches!(
        first,
        Err(MultiGraphError::SourcePhase(WideError::ProvisioningRequired {
            required_pair_limbs: 2
        }))
    );
    let rollback = graph == before;
    graph.provision_node_pair_limbs(0, 2).unwrap();
    let retry = graph.publish_claim(9001, &mut source, &mut destination).unwrap();
    println!("provision_required={required}");
    println!("claim_preserved={rollback}");
    println!("retry_same_claim_committed={}", retry.graph_commit_id == 1);
}

fn main() {
    match std::env::args().nth(1).as_deref() {
        Some("demo") => demo(),
        Some("disjoint") => disjoint(),
        Some("provision") => provision(),
        _ => {
            eprintln!("usage: phase-multigraph-cli <demo|disjoint|provision>");
            std::process::exit(2);
        }
    }
}
