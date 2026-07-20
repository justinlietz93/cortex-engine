#define _POSIX_C_SOURCE 200809L

#include "phase_causal_pair_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t iterations = UINT64_C(640000);
    const uint64_t batch = UINT64_C(32);
    pcc_coordinator_v0 coordinator;
    pwc_cell_v0 left;
    pwc_cell_v0 right;
    wc_cause_v0 left_cause;
    wc_cause_v0 right_cause;
    pcc_local_work_v0 left_work;
    pcc_local_work_v0 right_work;
    pcc_pair_receipt_v0 receipt;
    struct timespec start;
    struct timespec end;
    uint64_t index;
    uint64_t sink = 0u;
    double elapsed;

    pcc_coordinator_init(&coordinator);
    pwc_cell_init(&left, 10u, PWC_PHASE_AXIS_STORAGE);
    pwc_cell_init(&right, 20u, PWC_PHASE_AXIS_STORAGE);

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        if (index != 0u && index % batch == 0u) {
            pcc_coordinator_init(&coordinator);
            pwc_cell_init(&left, 10u, PWC_PHASE_AXIS_STORAGE);
            pwc_cell_init(&right, 20u, PWC_PHASE_AXIS_STORAGE);
        }
        left_cause = wc_external_input((uint32_t)(index % batch), 0u, 0u);
        right_cause = wc_external_input((uint32_t)(index % batch), 0u, 0u);
        left_work.expected_local_commit_id = left.world.accepted_transition_id;
        left_work.causes = &left_cause;
        left_work.cause_count = 1u;
        left_work.intents = NULL;
        left_work.intent_count = 0u;
        right_work.expected_local_commit_id = right.world.accepted_transition_id;
        right_work.causes = &right_cause;
        right_work.cause_count = 1u;
        right_work.intents = NULL;
        right_work.intent_count = 0u;
        receipt = pcc_transact_pair(
            &coordinator,
            &left,
            &left_work,
            &right,
            &right_work);
        if (receipt.status != PCC_STATUS_OK) {
            fprintf(stderr, "pair benchmark fault at iteration %" PRIu64 ": %u\n",
                    index, receipt.status);
            return 1;
        }
        sink ^= receipt.first.phase_fingerprint;
        sink ^= receipt.second.world_fingerprint;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"seconds\": %.9f,\n", elapsed);
    printf("  \"nanoseconds_per_pair_commit\": %.6f,\n",
           elapsed * 1000000000.0 / (double)iterations);
    printf("  \"pair_commits_per_second\": %.3f,\n",
           (double)iterations / elapsed);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
