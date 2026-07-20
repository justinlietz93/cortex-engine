#include "phase_graph_custody_v0.h"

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

static const uint32_t EDGES_UNSORTED[8] = {
    2u, 4u,
    0u, 2u,
    1u, 3u,
    0u, 1u
};

static const uint32_t EDGES_PERMUTED[8] = {
    3u, 1u,
    1u, 0u,
    4u, 2u,
    2u, 0u
};

static pgg_graph_v0 graph_ready(uint32_t pair_limb_limit, uint16_t health) {
    pgg_graph_v0 graph;
    pgg_receipt_v0 receipt;
    assert(pgg_graph_init(&graph, 81u, 9001u, ZONES, 5u,
                          EDGES_UNSORTED, 4u, pair_limb_limit) == PGG_STATUS_OK);
    receipt = pgg_bootstrap(&graph, 100u, 1u, health);
    assert(receipt.status == PGG_STATUS_OK);
    return graph;
}

static uint16_t active_health(const pgg_graph_v0 *graph) {
    int slot = wc_world_resolve(&graph->nodes[graph->active_index].cell.world,
                                graph->actor_key);
    assert(slot >= 0);
    return graph->nodes[graph->active_index].cell.world.actor_health[slot];
}

static void test_branching_custody_and_independent_residency(void) {
    pgg_graph_v0 graph = graph_ready(4u, 91u);
    pgg_receipt_v0 first;
    pgg_receipt_v0 second;
    assert(graph.edge_count == 4u);
    assert(graph.edges[0].node_a == 0u && graph.edges[0].node_b == 1u && graph.edges[0].edge_key == 1u);
    assert(graph.edges[1].node_a == 0u && graph.edges[1].node_b == 2u && graph.edges[1].edge_key == 2u);
    assert(graph.edges[2].node_a == 1u && graph.edges[2].node_b == 3u && graph.edges[2].edge_key == 3u);
    assert(graph.edges[3].node_a == 2u && graph.edges[3].node_b == 4u && graph.edges[3].edge_key == 4u);
    assert(pgg_evict_node(&graph, 1u).status == PGG_STATUS_OK);
    assert(pgg_evict_node(&graph, 3u).status == PGG_STATUS_OK);
    first = pgg_handoff(&graph, 201u, 2u,
                        graph.nodes[0].cell.world.accepted_transition_id,
                        graph.nodes[2].cell.world.accepted_transition_id,
                        2u, 1u);
    assert(first.status == PGG_STATUS_OK);
    assert(first.edge_index == 1u && first.edge_key == 2u);
    assert(graph.active_index == 2u);
    assert(pgg_advance_active(&graph, 2u, 11u, 22u).status == PGG_STATUS_OK);
    second = pgg_handoff(&graph, 202u, 4u,
                         graph.nodes[2].cell.world.accepted_transition_id,
                         graph.nodes[4].cell.world.accepted_transition_id,
                         3u, 1u);
    assert(second.status == PGG_STATUS_OK);
    assert(second.edge_index == 3u && second.edge_key == 4u);
    assert(graph.active_index == 4u);
    assert(graph.graph_commit_id == 2u);
    assert(active_health(&graph) == 91u);
    assert(pgg_evict_node(&graph, 0u).status == PGG_STATUS_OK);
    assert(pgg_evict_node(&graph, 2u).status == PGG_STATUS_OK);
    assert(pgg_advance_active(&graph, 2u, 33u, 44u).status == PGG_STATUS_OK);
    assert(graph.nodes[0].resident == 0u && graph.nodes[1].resident == 0u &&
           graph.nodes[2].resident == 0u && graph.nodes[3].resident == 0u &&
           graph.nodes[4].resident == 1u);
    puts("CP19 branching graph advances while inactive branches are nonresident: PASS");
}

static void test_edge_order_canonicalization(void) {
    pgg_graph_v0 left;
    pgg_graph_v0 right;
    uint32_t i;
    assert(pgg_graph_init(&left, 81u, 9001u, ZONES, 5u,
                          EDGES_UNSORTED, 4u, 4u) == PGG_STATUS_OK);
    assert(pgg_graph_init(&right, 81u, 9001u, ZONES, 5u,
                          EDGES_PERMUTED, 4u, 4u) == PGG_STATUS_OK);
    for (i = 0u; i < 4u; ++i) assert(memcmp(&left.edges[i], &right.edges[i], sizeof(left.edges[i])) == 0);
    assert(pgg_graph_fingerprint(&left) == pgg_graph_fingerprint(&right));
    assert(pgg_find_edge(&left, 2u, 0u) == 1u);
    assert(pgg_find_edge(&left, 4u, 2u) == 3u);
    puts("CP19 edge input order canonicalizes to stable scoped edge admission: PASS");
}

static void test_nonedge_stale_and_nonparticipant_isolation(void) {
    pgg_graph_v0 graph = graph_ready(4u, 77u);
    pgg_graph_v0 before = graph;
    pgg_receipt_v0 receipt;
    uint64_t node1_phase = pww_phase_fingerprint(&graph.nodes[1].cell.phase);
    uint64_t node1_world = wc_world_fingerprint(&graph.nodes[1].cell.world);
    uint64_t node3_phase = pww_phase_fingerprint(&graph.nodes[3].cell.phase);
    uint64_t node3_world = wc_world_fingerprint(&graph.nodes[3].cell.world);

    receipt = pgg_handoff(&graph, 301u, 4u,
                          graph.nodes[0].cell.world.accepted_transition_id,
                          graph.nodes[4].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PGG_STATUS_EDGE_NOT_FOUND);
    assert(memcmp(&graph, &before, sizeof(graph)) == 0);

    receipt = pgg_handoff(&graph, 301u, 2u,
                          graph.nodes[0].cell.world.accepted_transition_id + 1u,
                          graph.nodes[2].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PGG_STATUS_STALE_VERSION);
    assert(memcmp(&graph, &before, sizeof(graph)) == 0);

    receipt = pgg_handoff(&graph, 301u, 2u,
                          graph.nodes[0].cell.world.accepted_transition_id,
                          graph.nodes[2].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PGG_STATUS_OK);
    assert(pww_phase_fingerprint(&graph.nodes[1].cell.phase) == node1_phase);
    assert(wc_world_fingerprint(&graph.nodes[1].cell.world) == node1_world);
    assert(pww_phase_fingerprint(&graph.nodes[3].cell.phase) == node3_phase);
    assert(wc_world_fingerprint(&graph.nodes[3].cell.world) == node3_world);
    puts("CP19 nonedge and stale guards precede pair mutation; nonparticipants stay isolated: PASS");
}

static void test_corrupt_snapshot_atomicity(void) {
    pgg_graph_v0 graph = graph_ready(4u, 88u);
    pgg_graph_v0 before;
    pgg_receipt_v0 receipt;
    assert(pgg_evict_node(&graph, 3u).status == PGG_STATUS_OK);
    graph.nodes[3].snapshot[9] ^= 0x40u;
    before = graph;
    receipt = pgg_restore_node(&graph, 3u);
    assert(receipt.status == PGG_STATUS_SNAPSHOT_FAILURE);
    assert(memcmp(&graph, &before, sizeof(graph)) == 0);
    assert(graph.nodes[3].resident == 0u);
    puts("CP19 corrupt retained-node snapshot rejection is atomic: PASS");
}

static void test_provisioning_rollback_and_retry(void) {
    pgg_graph_v0 graph = graph_ready(1u, 66u);
    pgg_graph_v0 before;
    pgg_receipt_v0 receipt;
    uint32_t sequence;
    for (sequence = 2u; sequence <= 154u; ++sequence) {
        receipt = pgg_advance_active(&graph, sequence, sequence, 0u);
        assert(receipt.status == PGG_STATUS_OK);
    }
    before = graph;
    receipt = pgg_handoff(&graph, 401u, 2u,
                          graph.nodes[0].cell.world.accepted_transition_id,
                          graph.nodes[2].cell.world.accepted_transition_id,
                          155u, 1u);
    assert(receipt.status == PGG_STATUS_PROVISION_REQUIRED);
    assert(receipt.fault_participant == PGG_PARTICIPANT_SOURCE);
    assert(receipt.required_pair_limbs == 2u);
    assert(memcmp(&graph, &before, sizeof(graph)) == 0);
    assert(pgg_provision_node_pair_limbs(&graph, 0u, 2u) == PGG_STATUS_OK);
    receipt = pgg_handoff(&graph, 401u, 2u,
                          graph.nodes[0].cell.world.accepted_transition_id,
                          graph.nodes[2].cell.world.accepted_transition_id,
                          155u, 1u);
    assert(receipt.status == PGG_STATUS_OK);
    assert(graph.graph_commit_id == 1u);
    assert(graph.active_index == 2u);
    assert(active_health(&graph) == 66u);
    puts("CP19 provisioning fault rolls back graph and retries the same edge cause: PASS");
}

static void test_duplicate_replay_and_invalid_graphs(void) {
    pgg_graph_v0 left = graph_ready(4u, 91u);
    pgg_graph_v0 right = graph_ready(4u, 91u);
    pgg_graph_v0 before_duplicate;
    pgg_receipt_v0 receipt;
    uint32_t duplicate_edges[8] = {0u, 1u, 1u, 0u, 0u, 2u, 2u, 4u};
    uint32_t disconnected_edges[8] = {0u, 1u, 1u, 3u, 0u, 2u, 1u, 2u};
    pgg_graph_v0 invalid;

    assert(pgg_graph_init(&invalid, 82u, 9002u, ZONES, 5u,
                          duplicate_edges, 4u, 4u) == PGG_STATUS_DUPLICATE_EDGE);
    assert(pgg_graph_init(&invalid, 82u, 9002u, ZONES, 5u,
                          disconnected_edges, 4u, 4u) == PGG_STATUS_GRAPH_DISCONNECTED);

    assert(pgg_evict_node(&left, 1u).status == PGG_STATUS_OK);
    assert(pgg_evict_node(&right, 1u).status == PGG_STATUS_OK);
    assert(pgg_handoff(&left, 501u, 2u,
                       left.nodes[0].cell.world.accepted_transition_id,
                       left.nodes[2].cell.world.accepted_transition_id,
                       2u, 1u).status == PGG_STATUS_OK);
    assert(pgg_handoff(&right, 501u, 2u,
                       right.nodes[0].cell.world.accepted_transition_id,
                       right.nodes[2].cell.world.accepted_transition_id,
                       2u, 1u).status == PGG_STATUS_OK);
    before_duplicate = left;
    receipt = pgg_handoff(&left, 501u, 4u,
                          left.nodes[2].cell.world.accepted_transition_id,
                          left.nodes[4].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PGG_STATUS_DUPLICATE_IGNORED);
    assert(memcmp(&left, &before_duplicate, sizeof(left)) == 0);

    assert(pgg_advance_active(&left, 2u, 7u, 8u).status == PGG_STATUS_OK);
    assert(pgg_advance_active(&right, 2u, 7u, 8u).status == PGG_STATUS_OK);
    assert(pgg_handoff(&left, 502u, 4u,
                       left.nodes[2].cell.world.accepted_transition_id,
                       left.nodes[4].cell.world.accepted_transition_id,
                       3u, 1u).status == PGG_STATUS_OK);
    assert(pgg_handoff(&right, 502u, 4u,
                       right.nodes[2].cell.world.accepted_transition_id,
                       right.nodes[4].cell.world.accepted_transition_id,
                       3u, 1u).status == PGG_STATUS_OK);
    assert(pgg_graph_fingerprint(&left) == pgg_graph_fingerprint(&right));
    assert(memcmp(&left, &right, sizeof(left)) == 0);
    puts("CP19 duplicate handoff idempotence, graph validation, and deterministic replay: PASS");
}

int main(void) {
    test_branching_custody_and_independent_residency();
    test_edge_order_canonicalization();
    test_nonedge_stale_and_nonparticipant_isolation();
    test_corrupt_snapshot_atomicity();
    test_provisioning_rollback_and_retry();
    test_duplicate_replay_and_invalid_graphs();
    puts("PASS CP19 branching route graph custody");
    return 0;
}
