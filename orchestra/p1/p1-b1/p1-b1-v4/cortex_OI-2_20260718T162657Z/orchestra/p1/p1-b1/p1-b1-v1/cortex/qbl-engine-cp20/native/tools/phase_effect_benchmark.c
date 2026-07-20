#define _POSIX_C_SOURCE 200809L

#include "phase_effect_pipeline_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    const uint64_t iterations = UINT64_C(1000000);
    pe_source_version_v0 source = {7u, 3u, 100u, 10u, 0x1111u, 0x2222u};
    pe_effect_request_v0 requests[3] = {
        {PE_EFFECT_STREAM_REQUEST, 0u, 0u, 3u, 30u, 0u},
        {PE_EFFECT_AUDIO_COMMANDS, 0u, 0u, 2u, 20u, 0u},
        {PE_EFFECT_RENDER_COMMANDS, 0u, 0u, 1u, 10u, 0u},
    };
    pe_pipeline_v0 pipeline;
    struct timespec start;
    struct timespec end;
    uint64_t index;
    uint64_t sink = 0u;
    double elapsed;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        pe_consume_receipt_v0 receipt;
        if (pe_pipeline_init(&pipeline, 8u) != PE_STATUS_OK) return 1;
        if (pe_emit_batch(&pipeline, &source, requests, 3u).status != PE_STATUS_OK) return 1;
        receipt = pe_consume_next(&pipeline, &source, 1u);
        if (receipt.status != PE_STATUS_READY) return 1;
        sink ^= receipt.effect.effect_id;
        receipt = pe_consume_next(&pipeline, &source, 1u);
        if (receipt.status != PE_STATUS_READY) return 1;
        sink ^= receipt.effect.effect_id;
        receipt = pe_consume_next(&pipeline, &source, 1u);
        if (receipt.status != PE_STATUS_READY) return 1;
        sink ^= receipt.effect.effect_id;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"effects_per_iteration\": 3,\n");
    printf("  \"seconds\": %.9f,\n", elapsed);
    printf("  \"nanoseconds_per_emit_and_three_consumes\": %.6f,\n",
           elapsed * 1000000000.0 / (double)iterations);
    printf("  \"effect_records_per_second\": %.3f,\n",
           ((double)iterations * 3.0) / elapsed);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
