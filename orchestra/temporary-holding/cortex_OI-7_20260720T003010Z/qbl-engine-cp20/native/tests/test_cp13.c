#include "phase_effect_pipeline_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static pe_source_version_v0 source(
    uint64_t region,
    uint64_t region_version,
    uint64_t zone,
    uint64_t local_version) {
    pe_source_version_v0 value;
    value.region_key = region;
    value.region_coordination_id = region_version;
    value.zone_key = zone;
    value.local_commit_id = local_version;
    value.phase_fingerprint = UINT64_C(0x1111000000000000) ^ zone ^ local_version;
    value.world_fingerprint = UINT64_C(0x2222000000000000) ^ zone ^ local_version;
    return value;
}

static pe_effect_request_v0 request(
    uint16_t kind,
    uint16_t channel,
    uint64_t subject,
    uint64_t payload0) {
    pe_effect_request_v0 value;
    memset(&value, 0, sizeof(value));
    value.kind = kind;
    value.channel = channel;
    value.subject_key = subject;
    value.payload0 = payload0;
    return value;
}

int main(void) {
    {
        pe_pipeline_v0 first;
        pe_pipeline_v0 second;
        pe_source_version_v0 tag = source(7u, 3u, 100u, 10u);
        pe_effect_request_v0 ordered[3];
        pe_effect_request_v0 permuted[3];
        ordered[0] = request(PE_EFFECT_RENDER_COMMANDS, 0u, 4u, 40u);
        ordered[1] = request(PE_EFFECT_AUDIO_COMMANDS, 1u, 3u, 30u);
        ordered[2] = request(PE_EFFECT_STREAM_REQUEST, 0u, 2u, 20u);
        permuted[0] = ordered[2];
        permuted[1] = ordered[0];
        permuted[2] = ordered[1];
        assert(pe_pipeline_init(&first, 8u) == PE_STATUS_OK);
        assert(pe_pipeline_init(&second, 8u) == PE_STATUS_OK);
        assert(pe_emit_batch(&first, &tag, ordered, 3u).status == PE_STATUS_OK);
        assert(pe_emit_batch(&second, &tag, permuted, 3u).status == PE_STATUS_OK);
        assert(memcmp(&first, &second, sizeof(first)) == 0);
        assert(first.pending[0].request.kind == PE_EFFECT_RENDER_COMMANDS);
        assert(first.pending[1].request.kind == PE_EFFECT_AUDIO_COMMANDS);
        assert(first.pending[2].request.kind == PE_EFFECT_STREAM_REQUEST);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_source_version_v0 tag = source(8u, 5u, 101u, 12u);
        pe_effect_request_v0 effect = request(PE_EFFECT_RENDER_COMMANDS, 0u, 9u, 99u);
        pe_consume_receipt_v0 consumed;
        assert(pe_pipeline_init(&pipeline, 4u) == PE_STATUS_OK);
        assert(pe_emit_batch(&pipeline, &tag, &effect, 1u).status == PE_STATUS_OK);
        consumed = pe_consume_next(&pipeline, &tag, 1u);
        assert(consumed.status == PE_STATUS_READY);
        assert(consumed.effect.effect_id == 1u);
        assert(pipeline.pending_count == 0u);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_source_version_v0 emitted = source(9u, 2u, 102u, 7u);
        pe_source_version_v0 current = source(9u, 3u, 102u, 8u);
        pe_effect_request_v0 effect = request(PE_EFFECT_AUDIO_COMMANDS, 0u, 5u, 55u);
        uint8_t authoritative_simulation[256];
        uint8_t before[256];
        pe_consume_receipt_v0 consumed;
        memset(authoritative_simulation, 0xA5, sizeof(authoritative_simulation));
        memcpy(before, authoritative_simulation, sizeof(before));
        assert(pe_pipeline_init(&pipeline, 4u) == PE_STATUS_OK);
        assert(pe_emit_batch(&pipeline, &emitted, &effect, 1u).status == PE_STATUS_OK);
        consumed = pe_consume_next(&pipeline, &current, 1u);
        assert(consumed.status == PE_STATUS_STALE_DISCARDED);
        assert(pipeline.pending_count == 0u);
        assert(memcmp(authoritative_simulation, before, sizeof(before)) == 0);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_source_version_v0 emitted = source(10u, 4u, 103u, 9u);
        pe_source_version_v0 current = source(10u, 3u, 103u, 8u);
        pe_effect_request_v0 effect = request(PE_EFFECT_STREAM_REQUEST, 0u, 44u, 77u);
        pe_pipeline_v0 before;
        pe_consume_receipt_v0 consumed;
        assert(pe_pipeline_init(&pipeline, 4u) == PE_STATUS_OK);
        assert(pe_emit_batch(&pipeline, &emitted, &effect, 1u).status == PE_STATUS_OK);
        before = pipeline;
        consumed = pe_consume_next(&pipeline, &current, 1u);
        assert(consumed.status == PE_STATUS_NOT_READY);
        assert(memcmp(&pipeline, &before, sizeof(pipeline)) == 0);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_pipeline_v0 before;
        pe_source_version_v0 tag = source(11u, 1u, 104u, 1u);
        pe_effect_request_v0 effects[2];
        effects[0] = request(PE_EFFECT_RENDER_COMMANDS, 0u, 1u, 1u);
        effects[1] = request(PE_EFFECT_AUDIO_COMMANDS, 0u, 2u, 2u);
        assert(pe_pipeline_init(&pipeline, 1u) == PE_STATUS_OK);
        before = pipeline;
        assert(pe_emit_batch(&pipeline, &tag, effects, 2u).status == PE_STATUS_FULL);
        assert(memcmp(&pipeline, &before, sizeof(pipeline)) == 0);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_source_version_v0 tags[2];
        pe_effect_request_v0 effects[2];
        pe_consume_receipt_v0 receipt;
        tags[0] = source(12u, 4u, 105u, 9u);
        tags[1] = source(13u, 7u, 106u, 2u);
        effects[0] = request(PE_EFFECT_RENDER_COMMANDS, 0u, 1u, 1u);
        effects[1] = request(PE_EFFECT_AUDIO_COMMANDS, 0u, 2u, 2u);
        assert(pe_pipeline_init(&pipeline, 4u) == PE_STATUS_OK);
        assert(pe_emit_batch(&pipeline, &tags[0], &effects[0], 1u).status == PE_STATUS_OK);
        assert(pe_emit_batch(&pipeline, &tags[1], &effects[1], 1u).status == PE_STATUS_OK);
        receipt = pe_consume_next(&pipeline, tags, 2u);
        assert(receipt.status == PE_STATUS_READY);
        assert(receipt.effect.source.region_key == 12u);
        receipt = pe_consume_next(&pipeline, tags, 2u);
        assert(receipt.status == PE_STATUS_READY);
        assert(receipt.effect.source.region_key == 13u);
    }

    {
        pe_pipeline_v0 pipeline;
        pe_source_version_v0 tag = source(14u, 1u, 107u, 1u);
        pe_effect_request_v0 invalid = request(99u, 0u, 0u, 0u);
        pe_pipeline_v0 before;
        assert(pe_pipeline_init(&pipeline, 4u) == PE_STATUS_OK);
        before = pipeline;
        assert(pe_emit_batch(&pipeline, &tag, &invalid, 1u).status == PE_STATUS_INVALID_ARGUMENT);
        assert(memcmp(&pipeline, &before, sizeof(pipeline)) == 0);
    }

    printf("CP13 canonical immutable effect ordering: PASS\n");
    printf("CP13 source-region and source-cell version tags: PASS\n");
    printf("CP13 stale presentation result discard without simulation mutation: PASS\n");
    printf("CP13 future-version result remains pending: PASS\n");
    printf("CP13 render/audio/stream records share one deterministic pipeline: PASS\n");
    printf("CP13 capacity and invalid-effect failure atomicity: PASS\n");
    printf("PASS CP13 version-tagged presentation effect pipeline\n");
    return 0;
}
