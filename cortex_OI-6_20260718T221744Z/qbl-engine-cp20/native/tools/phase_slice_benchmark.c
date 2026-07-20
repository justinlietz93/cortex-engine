#define _POSIX_C_SOURCE 200809L
#include "phase_streamed_slice_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t iterations = 200000u;
    uint64_t index;
    uint64_t sink = 0u;
    struct timespec start;
    struct timespec end;
    double seconds;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        ps_streamed_zone_slice_v0 slice;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admitted;
        ps_slice_receipt_v0 activation;
        if (ps_slice_init(&slice, 7u, 1000u, 100u, 3u, 0u, 4u) != PS_STATUS_OK)
            return 1;
        if (ps_slice_bootstrap_actor(&slice, 1u, 100u).status != PS_STATUS_OK)
            return 2;
        memset(&input, 0, sizeof(input));
        input.effect_id = slice.stream_effect_id;
        input.asset_key = slice.asset_key;
        input.content_version = slice.content_version;
        input.variant = slice.variant;
        input.result = PC_RESULT_READY;
        input.content_hash = index + 1u;
        input.byte_length = 4096u;
        admitted = ps_slice_admit_completion(&slice, &input);
        if (admitted.status != PC_STATUS_ACCEPTED) return 3;
        activation = ps_slice_activate_zone(
            &slice, admitted.record.admission_id, 2u, 65536, 0, 0);
        if (activation.status != PS_STATUS_OK) return 4;
        sink ^= ps_slice_fingerprint(&slice);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    seconds = seconds_between(start, end);
    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"seconds\": %.9f,\n", seconds);
    printf("  \"nanoseconds_per_complete_slice\": %.6f,\n",
           seconds * 1e9 / (double)iterations);
    printf("  \"complete_slices_per_second\": %.3f,\n",
           (double)iterations / seconds);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
