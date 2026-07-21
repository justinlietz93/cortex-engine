#define _POSIX_C_SOURCE 200809L
#include "phase_return_journey_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t iterations = 50000u;
    uint64_t index;
    uint64_t sink = 0u;
    struct timespec start;
    struct timespec end;
    double seconds;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        pt_streamed_traversal_v0 traversal;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admission;
        prj_return_journey_v0 journey;
        if (pt_traversal_init(&traversal, 7u, 9001u, 1000u, 1001u,
                              200u, 4u, 0u, 4u, 4u) != PT_STATUS_OK)
            return 1;
        if (pt_bootstrap_source(&traversal, 1u, 91u).status != PT_STATUS_OK)
            return 2;
        if (pt_request_destination(&traversal, 1u).status != PT_STATUS_OK)
            return 3;
        memset(&input, 0, sizeof(input));
        input.effect_id = traversal.stream_effect_id;
        input.asset_key = traversal.destination_asset_key;
        input.content_version = traversal.content_version;
        input.variant = traversal.variant;
        input.result = PC_RESULT_READY;
        input.content_hash = index + 1u;
        input.byte_length = 8192u;
        admission = pt_admit_completion(&traversal, &input);
        if (admission.status != PC_STATUS_ACCEPTED) return 4;
        if (pt_traverse(&traversal, admission.record.admission_id, 2u, 2u).status !=
            PT_STATUS_OK) return 5;
        if (prj_init_from_completed_traversal(&journey, &traversal) != PRJ_STATUS_OK)
            return 6;
        if (prj_evict_origin(&journey).status != PRJ_STATUS_OK) return 7;
        if (prj_advance_active(&journey, 3u, index, 0u).status != PRJ_STATUS_OK)
            return 8;
        if (prj_restore_origin(&journey).status != PRJ_STATUS_OK) return 9;
        if (prj_return_to_origin(&journey, index + 1u, 4u, 3u).status !=
            PRJ_STATUS_OK) return 10;
        sink ^= prj_fingerprint(&journey);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    seconds = seconds_between(start, end);
    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"seconds\": %.9f,\n", seconds);
    printf("  \"nanoseconds_per_outbound_evict_restore_return\": %.6f,\n",
           seconds * 1e9 / (double)iterations);
    printf("  \"complete_return_journeys_per_second\": %.3f,\n",
           (double)iterations / seconds);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
