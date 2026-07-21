#define _POSIX_C_SOURCE 200809L
#include "phase_wide_v0.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

static double seconds(const struct timespec *a, const struct timespec *b) {
    return (double)(b->tv_sec - a->tv_sec) + (double)(b->tv_nsec - a->tv_nsec) / 1e9;
}

int main(void) {
    const uint32_t iterations = 1000000u;
    pww_cell_v0 cell;
    uint32_t index;
    uint64_t sink = 0u;
    struct timespec start;
    struct timespec end;
    pww_cell_init(&cell, 1u, 4u);
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        wc_cause_v0 cause = wc_external_input(index, 0u, 0u);
        pww_result_v0 result = pww_cell_transact(&cell, &cause, 1u, NULL, 0u);
        if (result.status == PWW_STATUS_PHASE_FAULT && result.qbl_status == QBL_WIDE_STATUS_WIDE_EXHAUSTED) {
            pww_cell_init(&cell, 1u, 4u);
            result = pww_cell_transact(&cell, &cause, 1u, NULL, 0u);
        }
        sink ^= result.phase_fingerprint;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    {
        double elapsed = seconds(&start, &end);
        printf("{\n  \"iterations\": %u,\n  \"seconds\": %.9f,\n  \"nanoseconds_per_wide_local_commit\": %.6f,\n  \"wide_local_commits_per_second\": %.3f,\n  \"sink\": %llu\n}\n",
               iterations, elapsed, elapsed * 1e9 / iterations,
               iterations / elapsed, (unsigned long long)sink);
    }
    return 0;
}
