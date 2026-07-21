#ifndef PHASE_STREAMED_SLICE_V0_H
#define PHASE_STREAMED_SLICE_V0_H

#include <stdint.h>

#include "phase_completion_stream_v0.h"
#include "phase_effect_pipeline_v0.h"
#include "phase_wide_v0.h"

#define PS_STATUS_OK 0u
#define PS_STATUS_INVALID_ARGUMENT 1u
#define PS_STATUS_ALREADY_BOOTSTRAPPED 2u
#define PS_STATUS_NOT_BOOTSTRAPPED 3u
#define PS_STATUS_EFFECT_FAILURE 4u
#define PS_STATUS_COMPLETION_UNKNOWN 5u
#define PS_STATUS_COMPLETION_NOT_READY 6u
#define PS_STATUS_COMPLETION_STALE 7u
#define PS_STATUS_ALREADY_ACTIVE 8u
#define PS_STATUS_PROVISION_REQUIRED 9u
#define PS_STATUS_PHASE_FAILURE 10u
#define PS_STATUS_WORLD_FAILURE 11u
#define PS_STATUS_DUPLICATE_IGNORED 12u

#define PS_SLICE_EFFECT_CAPACITY 8u
#define PS_SLICE_COMPLETION_CAPACITY 8u

typedef struct ps_streamed_zone_slice_v0 {
    pww_cell_v0 cell;
    pe_pipeline_v0 effects;
    pc_completion_stream_v0 completions;
    uint64_t region_key;
    uint64_t actor_key;
    uint64_t asset_key;
    uint64_t content_version;
    uint64_t variant;
    uint64_t stream_effect_id;
    uint64_t consumed_admission_id;
    uint8_t actor_spawned;
    uint8_t request_dispatched;
    uint8_t zone_active;
    uint8_t reserved0;
    uint32_t reserved1;
} ps_streamed_zone_slice_v0;

typedef struct ps_slice_receipt_v0 {
    uint32_t status;
    uint32_t primitive;
    uint32_t required_pair_limbs;
    uint32_t reserved;
    uint64_t local_commit_id;
    uint64_t stream_effect_id;
    uint64_t completion_admission_id;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} ps_slice_receipt_v0;

uint32_t ps_slice_init(
    ps_streamed_zone_slice_v0 *slice,
    uint64_t region_key,
    uint64_t zone_key,
    uint64_t asset_key,
    uint64_t content_version,
    uint64_t variant,
    uint32_t pair_limb_limit);

ps_slice_receipt_v0 ps_slice_bootstrap_actor(
    ps_streamed_zone_slice_v0 *slice,
    uint32_t source_sequence,
    uint16_t actor_health);

pc_admission_receipt_v0 ps_slice_admit_completion(
    ps_streamed_zone_slice_v0 *slice,
    const pc_completion_input_v0 *input);

ps_slice_receipt_v0 ps_slice_advance_local_cause(
    ps_streamed_zone_slice_v0 *slice,
    uint32_t source_sequence,
    uint64_t payload0,
    uint64_t payload1);

ps_slice_receipt_v0 ps_slice_activate_zone(
    ps_streamed_zone_slice_v0 *slice,
    uint64_t completion_admission_id,
    uint32_t source_sequence,
    int32_t target_x,
    int32_t target_y,
    int32_t target_z);

uint64_t ps_slice_fingerprint(const ps_streamed_zone_slice_v0 *slice);

#endif
