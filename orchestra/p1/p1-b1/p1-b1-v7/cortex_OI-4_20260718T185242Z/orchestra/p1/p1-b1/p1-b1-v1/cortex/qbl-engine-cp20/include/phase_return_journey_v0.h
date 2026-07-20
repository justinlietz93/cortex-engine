#ifndef PHASE_RETURN_JOURNEY_V0_H
#define PHASE_RETURN_JOURNEY_V0_H

#include <stdint.h>

#include "phase_cell_snapshot_v1.h"
#include "phase_zone_traversal_v0.h"

#define PRJ_STATUS_OK 0u
#define PRJ_STATUS_INVALID_ARGUMENT 1u
#define PRJ_STATUS_OUTBOUND_INCOMPLETE 2u
#define PRJ_STATUS_ORIGIN_NOT_EMPTY 3u
#define PRJ_STATUS_ALREADY_EVICTED 4u
#define PRJ_STATUS_NOT_EVICTED 5u
#define PRJ_STATUS_SNAPSHOT_FAILURE 6u
#define PRJ_STATUS_SNAPSHOT_MISMATCH 7u
#define PRJ_STATUS_ORIGIN_NOT_RESIDENT 8u
#define PRJ_STATUS_ALREADY_RETURNED 9u
#define PRJ_STATUS_ACTIVE_ACTOR_MISSING 10u
#define PRJ_STATUS_PROVISION_REQUIRED 11u
#define PRJ_STATUS_ACTIVE_PHASE_FAILURE 12u
#define PRJ_STATUS_ORIGIN_PHASE_FAILURE 13u
#define PRJ_STATUS_ACTIVE_WORLD_FAILURE 14u
#define PRJ_STATUS_ORIGIN_WORLD_FAILURE 15u
#define PRJ_STATUS_ORIGIN_SPAWN_REJECTED 16u
#define PRJ_STATUS_COMMIT_EXHAUSTED 17u
#define PRJ_STATUS_DUPLICATE_IGNORED 18u

#define PRJ_PARTICIPANT_NONE 0u
#define PRJ_PARTICIPANT_ACTIVE 1u
#define PRJ_PARTICIPANT_ORIGIN 2u

typedef struct prj_return_journey_v0 {
    pww_cell_v0 origin;
    pww_cell_v0 active;
    uint8_t origin_snapshot[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 origin_snapshot_receipt;
    uint64_t origin_snapshot_bytes;
    uint64_t region_key;
    uint64_t traveler_key;
    uint64_t origin_zone_key;
    uint64_t active_zone_key;
    uint64_t outbound_traversal_commit_id;
    uint64_t active_actor_key;
    uint64_t return_actor_key;
    uint64_t consumed_return_cause_id;
    uint64_t return_commit_id;
    uint8_t origin_resident;
    uint8_t origin_evicted;
    uint8_t returned;
    uint8_t reserved0;
    uint32_t reserved1;
} prj_return_journey_v0;

typedef struct prj_receipt_v0 {
    uint32_t status;
    uint32_t active_primitive;
    uint32_t origin_primitive;
    uint32_t required_pair_limbs;
    uint32_t fault_participant;
    uint32_t reserved;
    uint64_t return_commit_id;
    uint64_t active_local_commit_id;
    uint64_t origin_local_commit_id;
    uint64_t traveler_key;
    uint64_t active_actor_key;
    uint64_t return_actor_key;
    uint64_t origin_snapshot_bytes;
    uint64_t active_phase_fingerprint;
    uint64_t active_world_fingerprint;
    uint64_t origin_phase_fingerprint;
    uint64_t origin_world_fingerprint;
} prj_receipt_v0;

uint32_t prj_init_from_completed_traversal(
    prj_return_journey_v0 *journey,
    const pt_streamed_traversal_v0 *completed);

prj_receipt_v0 prj_evict_origin(prj_return_journey_v0 *journey);
prj_receipt_v0 prj_restore_origin(prj_return_journey_v0 *journey);
prj_receipt_v0 prj_advance_active(
    prj_return_journey_v0 *journey,
    uint32_t source_sequence,
    uint64_t payload0,
    uint64_t payload1);
uint32_t prj_provision_active_pair_limbs(
    prj_return_journey_v0 *journey,
    uint32_t new_limit);
prj_receipt_v0 prj_return_to_origin(
    prj_return_journey_v0 *journey,
    uint64_t return_cause_id,
    uint32_t active_sequence,
    uint32_t origin_sequence);
uint64_t prj_fingerprint(const prj_return_journey_v0 *journey);

#endif
