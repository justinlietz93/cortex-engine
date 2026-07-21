#ifndef PHASE_COMPLETION_STREAM_V0_H
#define PHASE_COMPLETION_STREAM_V0_H

#include <stddef.h>
#include <stdint.h>

#include "phase_effect_pipeline_v0.h"

#define PC_MAX_PENDING_REQUESTS 32u
#define PC_MAX_ADMITTED_COMPLETIONS 32u

#define PC_STATUS_OK 0u
#define PC_STATUS_INVALID_ARGUMENT 1u
#define PC_STATUS_FULL 2u
#define PC_STATUS_ADMISSION_ID_EXHAUSTED 3u
#define PC_STATUS_UNKNOWN_REQUEST 4u
#define PC_STATUS_MISMATCH 5u
#define PC_STATUS_ACCEPTED 6u
#define PC_STATUS_DUPLICATE_IGNORED 7u
#define PC_STATUS_REPLAYED 8u

#define PC_RESULT_READY 1u
#define PC_RESULT_NOT_FOUND 2u
#define PC_RESULT_FAILED 3u

typedef struct pc_pending_request_v0 {
    uint64_t effect_id;
    pe_source_version_v0 source;
    uint64_t asset_key;
    uint64_t content_version;
    uint64_t variant;
} pc_pending_request_v0;

typedef struct pc_completion_input_v0 {
    uint64_t effect_id;
    uint64_t asset_key;
    uint64_t content_version;
    uint64_t variant;
    uint32_t result;
    uint32_t reserved;
    uint64_t content_hash;
    uint64_t byte_length;
} pc_completion_input_v0;

typedef struct pc_completion_record_v0 {
    uint64_t admission_id;
    uint64_t effect_id;
    pe_source_version_v0 source;
    uint64_t asset_key;
    uint64_t content_version;
    uint64_t variant;
    uint32_t result;
    uint32_t reserved;
    uint64_t content_hash;
    uint64_t byte_length;
} pc_completion_record_v0;

typedef struct pc_completion_stream_v0 {
    uint64_t next_admission_id;
    uint32_t pending_count;
    uint32_t admitted_count;
    uint32_t pending_capacity;
    uint32_t admitted_capacity;
    pc_pending_request_v0 pending[PC_MAX_PENDING_REQUESTS];
    pc_completion_record_v0 admitted[PC_MAX_ADMITTED_COMPLETIONS];
} pc_completion_stream_v0;

typedef struct pc_registration_receipt_v0 {
    uint32_t status;
    uint32_t pending_count;
    uint64_t effect_id;
} pc_registration_receipt_v0;

typedef struct pc_admission_receipt_v0 {
    uint32_t status;
    uint32_t pending_count;
    uint32_t admitted_count;
    uint32_t reserved;
    pc_completion_record_v0 record;
} pc_admission_receipt_v0;

uint32_t pc_completion_stream_init(
    pc_completion_stream_v0 *stream,
    uint32_t pending_capacity,
    uint32_t admitted_capacity);

pc_registration_receipt_v0 pc_register_stream_effect(
    pc_completion_stream_v0 *stream,
    const pe_effect_record_v0 *effect);

pc_admission_receipt_v0 pc_admit_completion(
    pc_completion_stream_v0 *stream,
    const pc_completion_input_v0 *input);

pc_admission_receipt_v0 pc_replay_completion(
    pc_completion_stream_v0 *stream,
    const pc_completion_record_v0 *record);

uint64_t pc_completion_stream_fingerprint(const pc_completion_stream_v0 *stream);

#endif
