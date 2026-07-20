#define _POSIX_C_SOURCE 200809L

#include "phase_causal_region_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t iterations = UINT64_C(320000);
    const uint64_t batch = UINT64_C(32);
    const uint64_t zones[5] = {10u, 20u, 30u, 40u, 50u};
    pcr_region_v0 region;
    pcr_frontier_work_v0 work[4];
    wc_cause_v0 causes[4];
    pcr_frontier_receipt_v0 receipt;
    struct timespec start;
    struct timespec end;
    uint64_t index;
    uint64_t sink = 0u;
    double elapsed;
    uint32_t slot;

    if (pcr_region_init(&region, zones, 5u, PWC_PHASE_AXIS_STORAGE) != PCR_STATUS_OK) {
        return 1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        if (index != 0u && index % batch == 0u) {
            if (pcr_region_init(&region, zones, 5u, PWC_PHASE_AXIS_STORAGE) != PCR_STATUS_OK) {
                return 1;
            }
        }
        for (slot = 0u; slot < 4u; ++slot) {
            causes[slot] = wc_external_input((uint32_t)(index % batch), 0u, 0u);
            work[slot].slot = slot;
            work[slot].reserved = 0u;
            work[slot].expected_local_commit_id = region.cells[slot].world.accepted_transition_id;
            work[slot].causes = &causes[slot];
            work[slot].cause_count = 1u;
            work[slot].intents = NULL;
            work[slot].intent_count = 0u;
        }
        receipt = pcr_transact_frontier(&region, work, 4u);
        if (receipt.status != PCR_STATUS_OK) {
            fprintf(stderr, "region benchmark fault at iteration %" PRIu64 ": %u\n",
                    index, receipt.status);
            return 1;
        }
        for (slot = 0u; slot < 4u; ++slot) {
            sink ^= receipt.participants[slot].phase_fingerprint;
            sink ^= receipt.participants[slot].world_fingerprint;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"participants_per_frontier\": 4,\n");
    printf("  \"seconds\": %.9f,\n", elapsed);
    printf("  \"nanoseconds_per_frontier_commit\": %.6f,\n",
           elapsed * 1000000000.0 / (double)iterations);
    printf("  \"frontier_commits_per_second\": %.3f,\n",
           (double)iterations / elapsed);
    printf("  \"participant_commits_per_second\": %.3f,\n",
           ((double)iterations * 4.0) / elapsed);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
