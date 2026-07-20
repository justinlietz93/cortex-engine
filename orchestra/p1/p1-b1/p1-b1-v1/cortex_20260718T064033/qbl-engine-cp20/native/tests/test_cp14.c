#include "phase_completion_stream_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static pe_source_version_v0 source(uint64_t region, uint64_t region_version, uint64_t zone, uint64_t local) {
    pe_source_version_v0 value;
    memset(&value, 0, sizeof(value));
    value.region_key = region;
    value.region_coordination_id = region_version;
    value.zone_key = zone;
    value.local_commit_id = local;
    value.phase_fingerprint = UINT64_C(0x1111000000000000) ^ zone ^ local;
    value.world_fingerprint = UINT64_C(0x2222000000000000) ^ zone ^ local;
    return value;
}


static int same_source(const pe_source_version_v0 *left, const pe_source_version_v0 *right) {
    return left->region_key == right->region_key &&
           left->region_coordination_id == right->region_coordination_id &&
           left->zone_key == right->zone_key &&
           left->local_commit_id == right->local_commit_id &&
           left->phase_fingerprint == right->phase_fingerprint &&
           left->world_fingerprint == right->world_fingerprint;
}

static pe_effect_record_v0 effect(
    uint64_t effect_id,
    uint16_t kind,
    uint64_t asset_key,
    uint64_t content_version,
    uint64_t variant) {
    pe_effect_record_v0 value;
    memset(&value, 0, sizeof(value));
    value.effect_id = effect_id;
    value.source = source(7u, 3u, 100u, 10u);
    value.request.kind = kind;
    value.request.subject_key = asset_key;
    value.request.payload0 = content_version;
    value.request.payload1 = variant;
    return value;
}

static pc_completion_input_v0 completion(
    const pe_effect_record_v0 *request,
    uint64_t content_hash) {
    pc_completion_input_v0 value;
    memset(&value, 0, sizeof(value));
    value.effect_id = request->effect_id;
    value.asset_key = request->request.subject_key;
    value.content_version = request->request.payload0;
    value.variant = request->request.payload1;
    value.result = PC_RESULT_READY;
    value.content_hash = content_hash;
    value.byte_length = 4096u;
    return value;
}

int main(void) {
    pe_effect_record_v0 first = effect(1u, PE_EFFECT_STREAM_REQUEST, 10u, 3u, 0u);
    pe_effect_record_v0 second = effect(2u, PE_EFFECT_STREAM_REQUEST, 20u, 4u, 2u);

    {
        pc_completion_stream_v0 stream;
        pc_completion_stream_v0 before;
        pe_effect_record_v0 invalid = effect(3u, PE_EFFECT_RENDER_COMMANDS, 30u, 1u, 0u);
        assert(pc_completion_stream_init(&stream, 4u, 4u) == PC_STATUS_OK);
        before = stream;
        assert(pc_register_stream_effect(&stream, &invalid).status == PC_STATUS_INVALID_ARGUMENT);
        assert(memcmp(&stream, &before, sizeof(stream)) == 0);
    }

    {
        pc_completion_stream_v0 original;
        pc_completion_stream_v0 replay;
        pc_admission_receipt_v0 receipt;
        size_t index;
        assert(pc_completion_stream_init(&original, 4u, 4u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&original, &first).status == PC_STATUS_OK);
        assert(pc_register_stream_effect(&original, &second).status == PC_STATUS_OK);

        receipt = pc_admit_completion(&original, &(pc_completion_input_v0){
            2u, 20u, 4u, 2u, PC_RESULT_READY, 0u, 0x22u, 4096u});
        assert(receipt.status == PC_STATUS_ACCEPTED);
        assert(receipt.record.admission_id == 1u);
        assert(same_source(&receipt.record.source, &second.source));

        receipt = pc_admit_completion(&original, &(pc_completion_input_v0){
            1u, 10u, 3u, 0u, PC_RESULT_READY, 0u, 0x11u, 4096u});
        assert(receipt.status == PC_STATUS_ACCEPTED);
        assert(receipt.record.admission_id == 2u);
        assert(original.admitted[0].effect_id == 2u);
        assert(original.admitted[1].effect_id == 1u);

        assert(pc_completion_stream_init(&replay, 4u, 4u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&replay, &first).status == PC_STATUS_OK);
        assert(pc_register_stream_effect(&replay, &second).status == PC_STATUS_OK);
        for (index = 0u; index < original.admitted_count; ++index) {
            assert(pc_replay_completion(&replay, &original.admitted[index]).status == PC_STATUS_REPLAYED);
        }
        assert(pc_completion_stream_fingerprint(&replay) == pc_completion_stream_fingerprint(&original));
        assert(memcmp(&replay, &original, sizeof(original)) == 0);
    }

    {
        pc_completion_stream_v0 stream;
        pc_completion_stream_v0 before;
        pc_completion_input_v0 input = completion(&first, 0xaau);
        assert(pc_completion_stream_init(&stream, 2u, 2u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&stream, &first).status == PC_STATUS_OK);
        assert(pc_admit_completion(&stream, &input).status == PC_STATUS_ACCEPTED);
        before = stream;
        assert(pc_admit_completion(&stream, &input).status == PC_STATUS_DUPLICATE_IGNORED);
        assert(memcmp(&stream, &before, sizeof(stream)) == 0);
    }

    {
        pc_completion_stream_v0 stream;
        pc_completion_stream_v0 before;
        pc_completion_input_v0 input = completion(&first, 0xbbu);
        assert(pc_completion_stream_init(&stream, 2u, 2u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&stream, &first).status == PC_STATUS_OK);
        before = stream;
        input.content_version += 1u;
        assert(pc_admit_completion(&stream, &input).status == PC_STATUS_MISMATCH);
        assert(memcmp(&stream, &before, sizeof(stream)) == 0);
    }

    {
        pc_completion_stream_v0 left;
        pc_completion_stream_v0 right;
        pc_completion_input_v0 input = completion(&first, 0xccu);
        assert(pc_completion_stream_init(&left, 2u, 2u) == PC_STATUS_OK);
        assert(pc_completion_stream_init(&right, 2u, 2u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&left, &first).status == PC_STATUS_OK);
        assert(pc_register_stream_effect(&right, &first).status == PC_STATUS_OK);
        assert(pc_admit_completion(&left, &input).record.admission_id == 1u);
        assert(pc_admit_completion(&right, &input).record.admission_id == 1u);
    }

    {
        pc_completion_stream_v0 stream;
        pc_completion_stream_v0 before;
        pc_completion_input_v0 first_input = completion(&first, 1u);
        pc_completion_input_v0 second_input = completion(&second, 2u);
        assert(pc_completion_stream_init(&stream, 2u, 1u) == PC_STATUS_OK);
        assert(pc_register_stream_effect(&stream, &first).status == PC_STATUS_OK);
        assert(pc_register_stream_effect(&stream, &second).status == PC_STATUS_OK);
        assert(pc_admit_completion(&stream, &first_input).status == PC_STATUS_ACCEPTED);
        before = stream;
        assert(pc_admit_completion(&stream, &second_input).status == PC_STATUS_FULL);
        assert(memcmp(&stream, &before, sizeof(stream)) == 0);
    }

    printf("CP14 stream-effect registration boundary: PASS\n");
    printf("CP14 exact source-version inheritance without address retention: PASS\n");
    printf("CP14 external arrival order and deterministic replay: PASS\n");
    printf("CP14 duplicate completion idempotence: PASS\n");
    printf("CP14 mismatch and capacity failure atomicity: PASS\n");
    printf("CP14 scoped admission IDs with no global cadence: PASS\n");
    printf("PASS CP14 deterministic impure-completion admission stream\n");
    return 0;
}
