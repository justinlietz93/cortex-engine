#define _POSIX_C_SOURCE 200809L
#include "phase_graph_custody_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t zones[5] = {
        UINT64_C(4611688217451692032),
        UINT64_C(4611688217451692033),
        UINT64_C(4611688217451692034),
        UINT64_C(4611688217451692035),
        UINT64_C(4611688217451692036)
    };
    const uint32_t edges[8] = {2u, 4u, 0u, 2u, 1u, 3u, 0u, 1u};
    const uint64_t iterations = 50000u;
    struct timespec start;
    struct timespec end;
    uint64_t sink = 0u;
    uint64_t i;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0u; i < iterations; ++i) {
        pgg_graph_v0 graph;
        pgg_receipt_v0 receipt;
        if (pgg_graph_init(&graph, 81u, 9001u, zones, 5u, edges, 4u, 4u) != PGG_STATUS_OK)
            return 1;
        if (pgg_bootstrap(&graph, 100u, 1u, 91u).status != PGG_STATUS_OK)
            return 1;
        if (pgg_evict_node(&graph, 1u).status != PGG_STATUS_OK) return 1;
        if (pgg_evict_node(&graph, 3u).status != PGG_STATUS_OK) return 1;
        receipt = pgg_handoff(&graph, 201u, 2u,
                              graph.nodes[0].cell.world.accepted_transition_id,
                              graph.nodes[2].cell.world.accepted_transition_id,
                              2u, 1u);
        if (receipt.status != PGG_STATUS_OK) return 1;
        receipt = pgg_handoff(&graph, 202u, 4u,
                              graph.nodes[2].cell.world.accepted_transition_id,
                              graph.nodes[4].cell.world.accepted_transition_id,
                              3u, 1u);
        if (receipt.status != PGG_STATUS_OK) return 1;
        sink ^= pgg_graph_fingerprint(&graph);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    {
        double seconds = seconds_between(start, end);
        double ns = seconds * 1000000000.0 / (double)iterations;
        printf("{\n");
        printf("  \"iterations\": %" PRIu64 ",\n", iterations);
        printf("  \"graph_nodes\": 5,\n");
        printf("  \"graph_edges\": 4,\n");
        printf("  \"branch_handoffs_per_iteration\": 2,\n");
        printf("  \"seconds\": %.9f,\n", seconds);
        printf("  \"nanoseconds_per_two_handoff_branch\": %.6f,\n", ns);
        printf("  \"complete_branches_per_second\": %.3f,\n", (double)iterations / seconds);
        printf("  \"sink\": %" PRIu64 "\n", sink);
        printf("}\n");
    }
    return 0;
}
