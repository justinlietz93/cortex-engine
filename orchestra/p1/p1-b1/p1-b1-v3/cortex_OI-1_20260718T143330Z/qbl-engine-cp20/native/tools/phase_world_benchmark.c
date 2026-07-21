#define _POSIX_C_SOURCE 200809L
#include "phase_world_cell_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t batches = UINT64_C(100000);
    const uint64_t steps_per_batch = UINT64_C(64);
    const uint64_t iterations = batches * steps_per_batch;
    pwc_cell_v0 cell;
    wc_cause_v0 cause = wc_external_input(0u, 0u, 0u);
    pwc_transition_result_v0 result;
    struct timespec start;
    struct timespec end;
    uint64_t batch;
    uint64_t step;
    uint64_t sink = 0u;
    double elapsed;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (batch = 0u; batch < batches; ++batch) {
        if (pwc_cell_init(&cell, batch, PWC_PHASE_AXIS_STORAGE) != PWC_STATUS_OK) return 2;
        for (step = 0u; step < steps_per_batch; ++step) {
            cause.source_sequence = (uint32_t)step;
            result = pwc_cell_transact(&cell, &cause, 1u, NULL, 0u);
            if (result.status != PWC_STATUS_OK) return 3;
            sink ^= result.phase_fingerprint;
            sink ^= result.world_fingerprint;
            sink ^= result.primitive;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"seconds\": %.9f,\n", elapsed);
    printf("  \"nanoseconds_per_local_commit\": %.6f,\n", elapsed * 1e9 / (double)iterations);
    printf("  \"local_commits_per_second\": %.3f,\n", (double)iterations / elapsed);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
