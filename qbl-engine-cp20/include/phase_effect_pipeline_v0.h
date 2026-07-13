#ifndef PHASE_EFFECT_PIPELINE_V0_H
#define PHASE_EFFECT_PIPELINE_V0_H

#include <stddef.h>
#include <stdint.h>

#define PE_MAX_PENDING_EFFECTS 32u
#define PE_MAX_EMIT_BATCH 8u

#define PE_STATUS_OK 0u
#define PE_STATUS_NO_WORK 1u
#define PE_STATUS_INVALID_ARGUMENT 2u
#define PE_STATUS_FULL 3u
#define PE_STATUS_EFFECT_ID_EXHAUSTED 4u
#define PE_STATUS_READY 5u
#define PE_STATUS_STALE_DISCARDED 6u
#define PE_STATUS_NOT_READY 7u
#define PE_STATUS_SOURCE_NOT_FOUND 8u

#define PE_EFFECT_RENDER_COMMANDS 1u
#define PE_EFFECT_AUDIO_COMMANDS 2u
#define PE_EFFECT_STREAM_REQUEST 3u

#define PE_FLAG_NONE 0u
#define PE_FLAG_CRITICAL 1u
#define PE_FLAG_ALLOW_FALLBACK 2u

typedef struct pe_source_version_v0 {
    uint64_t region_key;
    uint64_t region_coordination_id;
    uint64_t zone_key;
    uint64_t local_commit_id;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pe_source_version_v0;

typedef struct pe_effect_request_v0 {
    uint16_t kind;
    uint16_t channel;
    uint32_t flags;
    uint64_t subject_key;
    uint64_t payload0;
    uint64_t payload1;
} pe_effect_request_v0;

typedef struct pe_effect_record_v0 {
    uint64_t effect_id;
    pe_source_version_v0 source;
    pe_effect_request_v0 request;
    uint64_t reserved;
} pe_effect_record_v0;

typedef struct pe_pipeline_v0 {
    uint64_t next_effect_id;
    uint32_t pending_count;
    uint32_t capacity;
    pe_effect_record_v0 pending[PE_MAX_PENDING_EFFECTS];
} pe_pipeline_v0;

typedef struct pe_emit_receipt_v0 {
    uint32_t status;
    uint32_t published_count;
    uint64_t first_effect_id;
    uint64_t last_effect_id;
    pe_source_version_v0 source;
} pe_emit_receipt_v0;

typedef struct pe_consume_receipt_v0 {
    uint32_t status;
    uint32_t remaining_count;
    pe_effect_record_v0 effect;
} pe_consume_receipt_v0;

uint32_t pe_pipeline_init(pe_pipeline_v0 *pipeline, uint32_t capacity);

pe_emit_receipt_v0 pe_emit_batch(
    pe_pipeline_v0 *pipeline,
    const pe_source_version_v0 *source,
    const pe_effect_request_v0 *requests,
    size_t request_count);

pe_consume_receipt_v0 pe_consume_next(
    pe_pipeline_v0 *pipeline,
    const pe_source_version_v0 *current_versions,
    size_t current_version_count);

uint64_t pe_pipeline_fingerprint(const pe_pipeline_v0 *pipeline);

#endif
