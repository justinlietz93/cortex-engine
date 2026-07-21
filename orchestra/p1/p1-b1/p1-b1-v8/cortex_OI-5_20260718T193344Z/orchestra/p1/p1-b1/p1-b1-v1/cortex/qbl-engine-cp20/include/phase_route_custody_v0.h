#ifndef PHASE_ROUTE_CUSTODY_V0_H
#define PHASE_ROUTE_CUSTODY_V0_H

#include <stddef.h>
#include <stdint.h>

#include "phase_cell_snapshot_v1.h"
#include "phase_wide_v0.h"

#define PRT_ROUTE_MAX_SLOTS 4u

#define PRT_STATUS_OK 0u
#define PRT_STATUS_INVALID_ARGUMENT 1u
#define PRT_STATUS_ALREADY_BOOTSTRAPPED 2u
#define PRT_STATUS_NOT_BOOTSTRAPPED 3u
#define PRT_STATUS_SLOT_RANGE 4u
#define PRT_STATUS_SLOT_NOT_RESIDENT 5u
#define PRT_STATUS_SLOT_ALREADY_RESIDENT 6u
#define PRT_STATUS_SLOT_NOT_EMPTY 7u
#define PRT_STATUS_ACTIVE_SLOT 8u
#define PRT_STATUS_NOT_ADJACENT 9u
#define PRT_STATUS_ACTOR_MISSING 10u
#define PRT_STATUS_STALE_VERSION 11u
#define PRT_STATUS_ALREADY_COMMITTED 12u
#define PRT_STATUS_PROVISION_REQUIRED 13u
#define PRT_STATUS_SOURCE_PHASE_FAILURE 14u
#define PRT_STATUS_DESTINATION_PHASE_FAILURE 15u
#define PRT_STATUS_SOURCE_WORLD_FAILURE 16u
#define PRT_STATUS_DESTINATION_WORLD_FAILURE 17u
#define PRT_STATUS_DESTINATION_SPAWN_REJECTED 18u
#define PRT_STATUS_SNAPSHOT_FAILURE 19u
#define PRT_STATUS_SNAPSHOT_MISMATCH 20u
#define PRT_STATUS_COMMIT_EXHAUSTED 21u
#define PRT_STATUS_DUPLICATE_IGNORED 22u

#define PRT_PARTICIPANT_NONE 0u
#define PRT_PARTICIPANT_SOURCE 1u
#define PRT_PARTICIPANT_DESTINATION 2u

typedef struct prt_route_slot_v0 {
    pww_cell_v0 cell;
    uint8_t snapshot[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 snapshot_receipt;
    uint64_t snapshot_bytes;
    uint64_t zone_key;
    uint8_t resident;
    uint8_t retained;
    uint16_t reserved0;
    uint32_t reserved1;
} prt_route_slot_v0;

typedef struct prt_route_v0 {
    prt_route_slot_v0 slots[PRT_ROUTE_MAX_SLOTS];
    uint64_t route_key;
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t route_commit_id;
    uint64_t consumed_handoff_cause_id;
    uint32_t route_length;
    uint32_t active_index;
    uint8_t bootstrapped;
    uint8_t reserved0[7];
} prt_route_v0;

typedef struct prt_receipt_v0 {
    uint32_t status;
    uint32_t source_primitive;
    uint32_t destination_primitive;
    uint32_t required_pair_limbs;
    uint32_t fault_participant;
    uint32_t source_index;
    uint32_t destination_index;
    uint32_t active_index;
    uint64_t route_commit_id;
    uint64_t source_local_commit_id;
    uint64_t destination_local_commit_id;
    uint64_t traveler_key;
    uint64_t actor_key;
    uint64_t snapshot_bytes;
    uint64_t source_phase_fingerprint;
    uint64_t source_world_fingerprint;
    uint64_t destination_phase_fingerprint;
    uint64_t destination_world_fingerprint;
} prt_receipt_v0;

uint32_t prt_route_init(prt_route_v0 *route,
                        uint64_t route_key,
                        uint64_t traveler_key,
                        const uint64_t *zone_keys,
                        size_t route_length,
                        uint32_t pair_limb_limit);

prt_receipt_v0 prt_bootstrap(prt_route_v0 *route,
                             uint64_t bootstrap_cause_id,
                             uint32_t source_sequence,
                             uint16_t actor_health);

prt_receipt_v0 prt_advance_active(prt_route_v0 *route,
                                  uint32_t source_sequence,
                                  uint64_t payload0,
                                  uint64_t payload1);

prt_receipt_v0 prt_evict_slot(prt_route_v0 *route, uint32_t slot_index);
prt_receipt_v0 prt_restore_slot(prt_route_v0 *route, uint32_t slot_index);

uint32_t prt_provision_slot_pair_limbs(prt_route_v0 *route,
                                       uint32_t slot_index,
                                       uint32_t new_limit);

prt_receipt_v0 prt_handoff(prt_route_v0 *route,
                           uint64_t handoff_cause_id,
                           uint32_t destination_index,
                           uint64_t expected_source_local_commit_id,
                           uint64_t expected_destination_local_commit_id,
                           uint32_t source_sequence,
                           uint32_t destination_sequence);

uint64_t prt_route_fingerprint(const prt_route_v0 *route);

#endif
