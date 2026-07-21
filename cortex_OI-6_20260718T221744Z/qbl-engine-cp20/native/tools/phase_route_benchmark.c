#define _POSIX_C_SOURCE 200809L
#include "phase_route_custody_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t zones[3] = {
        UINT64_C(4611688217451692032),
        UINT64_C(4611688217451692033),
        UINT64_C(4611688217451692034)
    };
    const uint64_t iterations = 50000u;
    struct timespec start;
    struct timespec end;
    uint64_t sink = 0u;
    uint64_t i;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0u; i < iterations; ++i) {
        prt_route_v0 route;
        prt_receipt_v0 receipt;
        if (prt_route_init(&route, 71u, 9001u, zones, 3u, 4u) != PRT_STATUS_OK)
            return 1;
        if (prt_bootstrap(&route, 100u, 1u, 91u).status != PRT_STATUS_OK)
            return 1;
        if (prt_evict_slot(&route, 2u).status != PRT_STATUS_OK)
            return 1;
        receipt = prt_handoff(&route, 201u, 1u,
                              route.slots[0].cell.world.accepted_transition_id,
                              route.slots[1].cell.world.accepted_transition_id,
                              2u, 1u);
        if (receipt.status != PRT_STATUS_OK) return 1;
        if (prt_restore_slot(&route, 2u).status != PRT_STATUS_OK)
            return 1;
        receipt = prt_handoff(&route, 202u, 2u,
                              route.slots[1].cell.world.accepted_transition_id,
                              route.slots[2].cell.world.accepted_transition_id,
                              3u, 1u);
        if (receipt.status != PRT_STATUS_OK) return 1;
        sink ^= prt_route_fingerprint(&route);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    {
        double seconds = seconds_between(start, end);
        double ns = seconds * 1000000000.0 / (double)iterations;
        printf("{\n");
        printf("  \"iterations\": %" PRIu64 ",\n", iterations);
        printf("  \"route_slots\": 3,\n");
        printf("  \"handoffs_per_iteration\": 2,\n");
        printf("  \"seconds\": %.9f,\n", seconds);
        printf("  \"nanoseconds_per_two_handoff_route\": %.6f,\n", ns);
        printf("  \"complete_routes_per_second\": %.3f,\n", (double)iterations / seconds);
        printf("  \"sink\": %" PRIu64 "\n", sink);
        printf("}\n");
    }
    return 0;
}
