#ifndef PHASE_ZONE_TRAVERSAL_V0_H
#define PHASE_ZONE_TRAVERSAL_V0_H

#include <stdint.h>

#include "phase_completion_stream_v0.h"
#include "phase_effect_pipeline_v0.h"
#include "phase_wide_v0.h"

#define PT_STATUS_OK 0u
#define PT_STATUS_INVALID_ARGUMENT 1u
#define PT_STATUS_ALREADY_BOOTSTRAPPED 2u
#define PT_STATUS_NOT_BOOTSTRAPPED 3u
#define PT_STATUS_ALREADY_REQUESTED 4u
#define PT_STATUS_NOT_REQUESTED 5u
#define PT_STATUS_EFFECT_FAILURE 6u
#define PT_STATUS_COMPLETION_UNKNOWN 7u
#define PT_STATUS_COMPLETION_NOT_READY 8u
#define PT_STATUS_COMPLETION_STALE 9u
#define PT_STATUS_ALREADY_TRAVERSED 10u
#define PT_STATUS_PROVISION_REQUIRED 11u
#define PT_STATUS_SOURCE_PHASE_FAILURE 12u
#define PT_STATUS_DESTINATION_PHASE_FAILURE 13u
#define PT_STATUS_SOURCE_WORLD_FAILURE 14u
#define PT_STATUS_DESTINATION_WORLD_FAILURE 15u
#define PT_STATUS_SOURCE_ACTOR_MISSING 16u
#define PT_STATUS_DESTINATION_SPAWN_REJECTED 17u
#define PT_STATUS_COMMIT_EXHAUSTED 18u
#define PT_STATUS_DUPLICATE_IGNORED 19u

#define PT_EFFECT_CAPACITY 8u
#define PT_COMPLETION_CAPACITY 8u

typedef struct pt_streamed_traversal_v0 {
    pww_cell_v0 source;
    pww_cell_v0 destination;
    pe_pipeline_v0 effects;
    pc_completion_stream_v0 completions;
    uint64_t region_key;
    uint64_t traveler_key;
    uint64_t destination_asset_key;
    uint64_t content_version;
    uint64_t variant;
    uint64_t stream_effect_id;
    uint64_t consumed_admission_id;
    uint64_t traversal_commit_id;
    uint64_t source_actor_key;
    uint64_t destination_actor_key;
    uint8_t source_bootstrapped;
    uint8_t destination_requested;
    uint8_t traversed;
    uint8_t reserved0;
    uint32_t reserved1;
} pt_streamed_traversal_v0;

typedef struct pt_traversal_receipt_v0 {
    uint32_t status;
    uint32_t source_primitive;
    uint32_t destination_primitive;
    uint32_t required_pair_limbs;
    uint64_t traversal_commit_id;
    uint64_t source_local_commit_id;
    uint64_t destination_local_commit_id;
    uint64_t stream_effect_id;
    uint64_t completion_admission_id;
    uint64_t traveler_key;
    uint64_t source_actor_key;
    uint64_t destination_actor_key;
    uint64_t source_phase_fingerprint;
    uint64_t source_world_fingerprint;
    uint64_t destination_phase_fingerprint;
    uint64_t destination_world_fingerprint;
} pt_traversal_receipt_v0;

uint32_t pt_traversal_init(
    pt_streamed_traversal_v0 *traversal,
    uint64_t region_key,
    uint64_t traveler_key,
    uint64_t source_zone_key,
    uint64_t destination_zone_key,
    uint64_t destination_asset_key,
    uint64_t content_version,
    uint64_t variant,
    uint32_t source_pair_limb_limit,
    uint32_t destination_pair_limb_limit);

pt_traversal_receipt_v0 pt_bootstrap_source(
    pt_streamed_traversal_v0 *traversal,
    uint32_t source_sequence,
    uint16_t actor_health);

pt_traversal_receipt_v0 pt_advance_source(
    pt_streamed_traversal_v0 *traversal,
    uint32_t source_sequence,
    uint64_t payload0,
    uint64_t payload1);

pt_traversal_receipt_v0 pt_advance_destination(
    pt_streamed_traversal_v0 *traversal,
    uint32_t source_sequence,
    uint64_t payload0,
    uint64_t payload1);

pt_traversal_receipt_v0 pt_request_destination(
    pt_streamed_traversal_v0 *traversal,
    uint32_t source_sequence);

pc_admission_receipt_v0 pt_admit_completion(
    pt_streamed_traversal_v0 *traversal,
    const pc_completion_input_v0 *input);

uint32_t pt_provision_destination_pair_limbs(
    pt_streamed_traversal_v0 *traversal,
    uint32_t new_limit);

pt_traversal_receipt_v0 pt_traverse(
    pt_streamed_traversal_v0 *traversal,
    uint64_t completion_admission_id,
    uint32_t source_sequence,
    uint32_t destination_sequence);

uint64_t pt_traversal_fingerprint(const pt_streamed_traversal_v0 *traversal);

#endif
