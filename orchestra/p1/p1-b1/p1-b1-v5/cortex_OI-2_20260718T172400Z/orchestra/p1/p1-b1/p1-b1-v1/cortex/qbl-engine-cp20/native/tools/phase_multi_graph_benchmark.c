#define _POSIX_C_SOURCE 200809L
#include "phase_multi_graph_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static uint64_t nanos(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * UINT64_C(1000000000) + (uint64_t)ts.tv_nsec;
}

int main(void) {
    static const uint64_t zones[5] = {
        UINT64_C(4611688217451692032), UINT64_C(4611688217451692033),
        UINT64_C(4611688217451692034), UINT64_C(4611688217451692035),
        UINT64_C(4611688217451692036)
    };
    static const uint32_t edges[8] = {2u,4u, 0u,2u, 1u,3u, 0u,1u};
    const uint64_t iterations = 50000u;
    uint64_t start;
    uint64_t end;
    uint64_t sink = 0u;
    uint64_t i;
    start = nanos();
    for (i = 0u; i < iterations; ++i) {
        pmg_graph_v0 graph;
        pmg_request_v0 requests[2];
        pmg_claim_result_v0 results[2];
        pmg_receipt_v0 receipt;
        uint32_t t1;
        uint32_t t2;
        pmg_graph_init(&graph, 91u, zones, 5u, edges, 4u, 4u);
        pmg_bootstrap_traveler(&graph, 9002u, 0u, 100u, 1u, 80u);
        pmg_bootstrap_traveler(&graph, 9001u, 0u, 101u, 2u, 91u);
        t1 = pmg_find_traveler(&graph, 9001u);
        t2 = pmg_find_traveler(&graph, 9002u);
        requests[0].request_key = 22u;
        requests[0].traveler_key = 9002u;
        requests[0].handoff_cause_id = 202u;
        requests[0].expected_source_local_commit_id = graph.nodes[0].cell.world.accepted_transition_id;
        requests[0].expected_destination_local_commit_id = graph.nodes[1].cell.world.accepted_transition_id;
        requests[0].destination_node = 1u;
        requests[0].source_sequence = 3u;
        requests[0].destination_sequence = 1u;
        requests[0].reserved0 = 0u;
        requests[1] = requests[0];
        requests[1].request_key = 11u;
        requests[1].traveler_key = 9001u;
        requests[1].handoff_cause_id = 201u;
        pmg_admit_claims(&graph, 501u, requests, 2u, results, 2u);
        receipt = pmg_publish_claim(&graph, 9001u);
        sink ^= pmg_graph_fingerprint(&graph) ^ receipt.actor_key ^ t1 ^ t2;
    }
    end = nanos();
    {
        double seconds = (double)(end - start) / 1000000000.0;
        double ns = (double)(end - start) / (double)iterations;
        printf("{\n");
        printf("  \"iterations\": %" PRIu64 ",\n", iterations);
        printf("  \"travelers_per_iteration\": 2,\n");
        printf("  \"same_edge_requests_per_iteration\": 2,\n");
        printf("  \"seconds\": %.9f,\n", seconds);
        printf("  \"nanoseconds_per_conflict_and_handoff\": %.6f,\n", ns);
        printf("  \"complete_conflicts_per_second\": %.3f,\n", (double)iterations / seconds);
        printf("  \"sink\": %" PRIu64 "\n", sink);
        printf("}\n");
    }
    return 0;
}
