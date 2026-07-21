#define _POSIX_C_SOURCE 200809L

#include "phase_completion_stream_v0.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

static pe_effect_record_v0 effect(uint64_t effect_id, uint64_t asset_key) {
    pe_effect_record_v0 value;
    memset(&value, 0, sizeof(value));
    value.effect_id = effect_id;
    value.source.region_key = 7u;
    value.source.region_coordination_id = 3u;
    value.source.zone_key = 100u;
    value.source.local_commit_id = 10u;
    value.source.phase_fingerprint = 0x1111u;
    value.source.world_fingerprint = 0x2222u;
    value.request.kind = PE_EFFECT_STREAM_REQUEST;
    value.request.subject_key = asset_key;
    value.request.payload0 = 1u;
    return value;
}

static pc_completion_input_v0 completion(const pe_effect_record_v0 *request) {
    pc_completion_input_v0 value;
    memset(&value, 0, sizeof(value));
    value.effect_id = request->effect_id;
    value.asset_key = request->request.subject_key;
    value.content_version = request->request.payload0;
    value.variant = request->request.payload1;
    value.result = PC_RESULT_READY;
    value.content_hash = request->effect_id * UINT64_C(0x9e3779b97f4a7c15);
    value.byte_length = 4096u;
    return value;
}

int main(void) {
    const uint64_t iterations = UINT64_C(1000000);
    pe_effect_record_v0 effects[3] = {effect(1u, 10u), effect(2u, 20u), effect(3u, 30u)};
    pc_completion_input_v0 inputs[3] = {
        completion(&effects[1]), completion(&effects[2]), completion(&effects[0])};
    struct timespec start;
    struct timespec end;
    uint64_t index;
    uint64_t sink = 0u;
    double elapsed;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (index = 0u; index < iterations; ++index) {
        pc_completion_stream_v0 stream;
        size_t cursor;
        if (pc_completion_stream_init(&stream, 4u, 4u) != PC_STATUS_OK) return 1;
        for (cursor = 0u; cursor < 3u; ++cursor) {
            if (pc_register_stream_effect(&stream, &effects[cursor]).status != PC_STATUS_OK) return 1;
        }
        for (cursor = 0u; cursor < 3u; ++cursor) {
            pc_admission_receipt_v0 receipt = pc_admit_completion(&stream, &inputs[cursor]);
            if (receipt.status != PC_STATUS_ACCEPTED) return 1;
            sink ^= receipt.record.effect_id ^ receipt.record.admission_id;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", iterations);
    printf("  \"completions_per_iteration\": 3,\n");
    printf("  \"seconds\": %.9f,\n", elapsed);
    printf("  \"nanoseconds_per_register_and_admit_triplet\": %.6f,\n",
           elapsed * 1000000000.0 / (double)iterations);
    printf("  \"completion_admissions_per_second\": %.3f,\n",
           ((double)iterations * 3.0) / elapsed);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
