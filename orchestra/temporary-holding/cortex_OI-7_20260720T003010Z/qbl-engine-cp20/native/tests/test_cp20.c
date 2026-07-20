#include "phase_multi_graph_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const uint64_t ZONES[5] = {
    UINT64_C(4611688217451692032),
    UINT64_C(4611688217451692033),
    UINT64_C(4611688217451692034),
    UINT64_C(4611688217451692035),
    UINT64_C(4611688217451692036)
};

static const uint32_t EDGES[8] = {
    2u, 4u,
    0u, 2u,
    1u, 3u,
    0u, 1u
};

static pmg_graph_v0 graph_base(uint32_t pair_limb_limit) {
    pmg_graph_v0 graph;
    assert(pmg_graph_init(&graph, 91u, ZONES, 5u, EDGES, 4u,
                          pair_limb_limit) == PMG_STATUS_OK);
    return graph;
}

static uint16_t traveler_health(const pmg_graph_v0 *graph, uint64_t traveler_key) {
    uint32_t traveler_index = pmg_find_traveler(graph, traveler_key);
    const pmg_traveler_v0 *traveler;
    int actor_slot;
    assert(traveler_index != PMG_TRAVELER_NONE);
    traveler = &graph->travelers[traveler_index];
    actor_slot = wc_world_resolve(&graph->nodes[traveler->current_node].cell.world,
                                  traveler->actor_key);
    assert(actor_slot >= 0);
    return graph->nodes[traveler->current_node].cell.world.actor_health[actor_slot];
}

static pmg_request_v0 request_for(const pmg_graph_v0 *graph,
                                  uint64_t request_key,
                                  uint64_t traveler_key,
                                  uint64_t cause_id,
                                  uint32_t destination,
                                  uint32_t source_sequence,
                                  uint32_t destination_sequence) {
    pmg_request_v0 request;
    uint32_t traveler_index = pmg_find_traveler(graph, traveler_key);
    uint32_t source;
    memset(&request, 0, sizeof(request));
    assert(traveler_index != PMG_TRAVELER_NONE);
    source = graph->travelers[traveler_index].current_node;
    request.request_key = request_key;
    request.traveler_key = traveler_key;
    request.handoff_cause_id = cause_id;
    request.expected_source_local_commit_id =
        graph->nodes[source].cell.world.accepted_transition_id;
    request.expected_destination_local_commit_id =
        graph->nodes[destination].cell.world.accepted_transition_id;
    request.destination_node = destination;
    request.source_sequence = source_sequence;
    request.destination_sequence = destination_sequence;
    return request;
}

static void bootstrap_three(pmg_graph_v0 *graph) {
    assert(pmg_bootstrap_traveler(graph, 9002u, 0u, 100u, 1u, 80u).status == PMG_STATUS_OK);
    assert(pmg_bootstrap_traveler(graph, 9001u, 0u, 101u, 2u, 91u).status == PMG_STATUS_OK);
    assert(pmg_bootstrap_traveler(graph, 9003u, 3u, 102u, 1u, 77u).status == PMG_STATUS_OK);
}

static void test_same_edge_conflict_and_pair_local_publication(void) {
    pmg_graph_v0 graph = graph_base(4u);
    pmg_request_v0 requests[2];
    pmg_claim_result_v0 results[2];
    pmg_receipt_v0 receipt;
    uint64_t node2_phase;
    uint64_t node2_world;
    uint64_t node3_phase;
    uint64_t node3_world;
    uint64_t node4_phase;
    uint64_t node4_world;
    uint32_t t9001;
    uint32_t t9002;
    bootstrap_three(&graph);
    t9001 = pmg_find_traveler(&graph, 9001u);
    t9002 = pmg_find_traveler(&graph, 9002u);
    assert(graph.nodes[0].occupant_mask == ((1u << t9001) | (1u << t9002)));
    node2_phase = pww_phase_fingerprint(&graph.nodes[2].cell.phase);
    node2_world = wc_world_fingerprint(&graph.nodes[2].cell.world);
    node3_phase = pww_phase_fingerprint(&graph.nodes[3].cell.phase);
    node3_world = wc_world_fingerprint(&graph.nodes[3].cell.world);
    node4_phase = pww_phase_fingerprint(&graph.nodes[4].cell.phase);
    node4_world = wc_world_fingerprint(&graph.nodes[4].cell.world);

    requests[0] = request_for(&graph, 22u, 9002u, 202u, 1u, 3u, 1u);
    requests[1] = request_for(&graph, 11u, 9001u, 201u, 1u, 3u, 1u);
    assert(pmg_admit_claims(&graph, 501u, requests, 2u, results, 2u) == PMG_STATUS_OK);
    assert(results[0].traveler_key == 9001u && results[0].status == PMG_STATUS_OK);
    assert(results[1].traveler_key == 9002u &&
           results[1].status == PMG_STATUS_EDGE_CONFLICT_LOST);
    assert(graph.edge_claim_owner[0] == 9001u);
    assert(graph.node_claim_owner[0] == 9001u);
    assert(graph.node_claim_owner[1] == 9001u);
    receipt = pmg_publish_claim(&graph, 9001u);
    assert(receipt.status == PMG_STATUS_OK);
    assert(receipt.edge_index == 0u && receipt.edge_key == 1u);
    assert(graph.graph_commit_id == 1u && graph.claims_pending == 0u);
    assert(graph.travelers[t9001].current_node == 1u);
    assert(graph.travelers[t9002].current_node == 0u);
    assert(traveler_health(&graph, 9001u) == 91u);
    assert(traveler_health(&graph, 9002u) == 80u);
    assert(graph.nodes[0].occupant_mask == (1u << t9002));
    assert(graph.nodes[1].occupant_mask == (1u << t9001));
    assert(pww_phase_fingerprint(&graph.nodes[2].cell.phase) == node2_phase);
    assert(wc_world_fingerprint(&graph.nodes[2].cell.world) == node2_world);
    assert(pww_phase_fingerprint(&graph.nodes[3].cell.phase) == node3_phase);
    assert(wc_world_fingerprint(&graph.nodes[3].cell.world) == node3_world);
    assert(pww_phase_fingerprint(&graph.nodes[4].cell.phase) == node4_phase);
    assert(wc_world_fingerprint(&graph.nodes[4].cell.world) == node4_world);
    puts("CP20 deterministic same-edge conflict selects the stable traveler key: PASS");
    puts("CP20 winning handoff publishes only its source/destination pair: PASS");
}

static pmg_graph_v0 disjoint_ready(void) {
    pmg_graph_v0 graph = graph_base(4u);
    assert(pmg_bootstrap_traveler(&graph, 9001u, 0u, 100u, 1u, 91u).status == PMG_STATUS_OK);
    assert(pmg_bootstrap_traveler(&graph, 9003u, 3u, 101u, 1u, 77u).status == PMG_STATUS_OK);
    return graph;
}

static void admit_disjoint(pmg_graph_v0 *graph) {
    pmg_request_v0 requests[2];
    pmg_claim_result_v0 results[2];
    requests[0] = request_for(graph, 31u, 9003u, 301u, 1u, 2u, 1u);
    requests[1] = request_for(graph, 21u, 9001u, 201u, 2u, 2u, 1u);
    assert(pmg_admit_claims(graph, 601u, requests, 2u, results, 2u) == PMG_STATUS_OK);
    assert(results[0].status == PMG_STATUS_OK);
    assert(results[1].status == PMG_STATUS_OK);
    assert(graph->claims_pending == 2u);
}

static void test_disjoint_claims_publish_in_any_order(void) {
    pmg_graph_v0 left = disjoint_ready();
    pmg_graph_v0 right = disjoint_ready();
    admit_disjoint(&left);
    admit_disjoint(&right);
    assert(pmg_publish_claim(&left, 9003u).status == PMG_STATUS_OK);
    assert(pmg_publish_claim(&left, 9001u).status == PMG_STATUS_OK);
    assert(pmg_publish_claim(&right, 9001u).status == PMG_STATUS_OK);
    assert(pmg_publish_claim(&right, 9003u).status == PMG_STATUS_OK);
    assert(left.graph_commit_id == 2u && right.graph_commit_id == 2u);
    assert(memcmp(&left, &right, sizeof(left)) == 0);
    assert(pmg_graph_fingerprint(&left) == pmg_graph_fingerprint(&right));
    puts("CP20 disjoint pair-local claims commute without a graph-wide scheduler: PASS");
}

static void test_node_conflict_and_explicit_ownership(void) {
    pmg_graph_v0 graph = graph_base(4u);
    pmg_request_v0 requests[2];
    pmg_claim_result_v0 results[2];
    assert(pmg_bootstrap_traveler(&graph, 9001u, 0u, 100u, 1u, 91u).status == PMG_STATUS_OK);
    assert(pmg_bootstrap_traveler(&graph, 9002u, 2u, 101u, 1u, 80u).status == PMG_STATUS_OK);
    requests[0] = request_for(&graph, 11u, 9001u, 201u, 2u, 2u, 1u);
    requests[1] = request_for(&graph, 22u, 9002u, 202u, 4u, 2u, 1u);
    assert(pmg_admit_claims(&graph, 701u, requests, 2u, results, 2u) == PMG_STATUS_OK);
    assert(results[0].traveler_key == 9001u && results[0].status == PMG_STATUS_OK);
    assert(results[1].traveler_key == 9002u &&
           results[1].status == PMG_STATUS_NODE_CONFLICT_LOST);
    assert(graph.node_claim_owner[0] == 9001u);
    assert(graph.node_claim_owner[2] == 9001u);
    assert(graph.edge_claim_owner[1] == 9001u);
    assert(pmg_advance_node(&graph, 0u, 3u, 1u, 2u).status == PMG_STATUS_CLAIMS_PENDING);
    puts("CP20 node and edge ownership is explicit while admitted claims are pending: PASS");
}

static void test_provisioning_rollback_and_retry(void) {
    pmg_graph_v0 graph = graph_base(1u);
    pmg_request_v0 request;
    pmg_claim_result_v0 result;
    pmg_graph_v0 before;
    pmg_receipt_v0 receipt;
    uint32_t sequence;
    assert(pmg_bootstrap_traveler(&graph, 9001u, 0u, 100u, 1u, 66u).status == PMG_STATUS_OK);
    for (sequence = 2u; sequence <= 154u; ++sequence) {
        assert(pmg_advance_node(&graph, 0u, sequence, sequence, 0u).status == PMG_STATUS_OK);
    }
    request = request_for(&graph, 41u, 9001u, 401u, 2u, 155u, 1u);
    assert(pmg_admit_claims(&graph, 801u, &request, 1u, &result, 1u) == PMG_STATUS_OK);
    assert(result.status == PMG_STATUS_OK);
    before = graph;
    receipt = pmg_publish_claim(&graph, 9001u);
    assert(receipt.status == PMG_STATUS_PROVISION_REQUIRED);
    assert(receipt.fault_participant == PMG_PARTICIPANT_SOURCE);
    assert(receipt.required_pair_limbs == 2u);
    assert(memcmp(&graph, &before, sizeof(graph)) == 0);
    assert(pmg_provision_node_pair_limbs(&graph, 0u, 2u) == PMG_STATUS_OK);
    receipt = pmg_publish_claim(&graph, 9001u);
    assert(receipt.status == PMG_STATUS_OK);
    assert(graph.graph_commit_id == 1u);
    assert(traveler_health(&graph, 9001u) == 66u);
    puts("CP20 provisioning failure preserves the claimed pair and retries exactly once: PASS");
}

static void test_eviction_corruption_duplicate_and_replay(void) {
    pmg_graph_v0 left = graph_base(4u);
    pmg_graph_v0 right = graph_base(4u);
    pmg_request_v0 request_left;
    pmg_request_v0 request_right;
    pmg_claim_result_v0 result;
    pmg_graph_v0 before_duplicate;
    pmg_graph_v0 before_corrupt;
    pmg_receipt_v0 receipt;
    assert(pmg_bootstrap_traveler(&left, 9001u, 0u, 100u, 1u, 91u).status == PMG_STATUS_OK);
    assert(pmg_bootstrap_traveler(&right, 9001u, 0u, 100u, 1u, 91u).status == PMG_STATUS_OK);
    assert(pmg_evict_node(&left, 4u).status == PMG_STATUS_OK);
    assert(pmg_evict_node(&right, 4u).status == PMG_STATUS_OK);
    left.nodes[4].snapshot[9] ^= 0x40u;
    before_corrupt = left;
    assert(pmg_restore_node(&left, 4u).status == PMG_STATUS_SNAPSHOT_FAILURE);
    assert(memcmp(&left, &before_corrupt, sizeof(left)) == 0);
    left.nodes[4].snapshot[9] ^= 0x40u;
    assert(pmg_restore_node(&left, 4u).status == PMG_STATUS_OK);
    assert(pmg_restore_node(&right, 4u).status == PMG_STATUS_OK);

    request_left = request_for(&left, 51u, 9001u, 501u, 2u, 2u, 1u);
    request_right = request_for(&right, 51u, 9001u, 501u, 2u, 2u, 1u);
    assert(pmg_admit_claims(&left, 901u, &request_left, 1u, &result, 1u) == PMG_STATUS_OK);
    assert(result.status == PMG_STATUS_OK);
    assert(pmg_admit_claims(&right, 901u, &request_right, 1u, &result, 1u) == PMG_STATUS_OK);
    assert(result.status == PMG_STATUS_OK);
    assert(pmg_publish_claim(&left, 9001u).status == PMG_STATUS_OK);
    assert(pmg_publish_claim(&right, 9001u).status == PMG_STATUS_OK);
    before_duplicate = left;
    request_left = request_for(&left, 52u, 9001u, 501u, 4u, 2u, 1u);
    assert(pmg_admit_claims(&left, 902u, &request_left, 1u, &result, 1u) == PMG_STATUS_OK);
    assert(result.status == PMG_STATUS_DUPLICATE_IGNORED);
    assert(memcmp(&left, &before_duplicate, sizeof(left)) == 0);
    receipt = pmg_publish_claim(&left, 9001u);
    assert(receipt.status == PMG_STATUS_NO_CLAIM);
    assert(memcmp(&left, &right, sizeof(left)) == 0);
    assert(pmg_graph_fingerprint(&left) == pmg_graph_fingerprint(&right));
    puts("CP20 empty-node retention, corrupt restore atomicity, duplicate idempotence, and replay: PASS");
}

int main(void) {
    test_same_edge_conflict_and_pair_local_publication();
    test_disjoint_claims_publish_in_any_order();
    test_node_conflict_and_explicit_ownership();
    test_provisioning_rollback_and_retry();
    test_eviction_corruption_duplicate_and_replay();
    puts("PASS CP20 bounded multi-traveler graph occupancy");
    return 0;
}
