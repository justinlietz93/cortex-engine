#ifndef PHASE_WIDE_V0_H
#define PHASE_WIDE_V0_H

#include "qbl_wide_v0.h"
#include "world_core_v0.h"

#include <stddef.h>
#include <stdint.h>

#define PWW_AXIS_STORAGE 16u
#define PWW_REGION_MAX_CELLS 4u

#define PWW_AXIS_ACTIVE 1u
#define PWW_AXIS_LATCHED 2u

#define PWW_STATUS_OK 0u
#define PWW_STATUS_NO_WORK 1u
#define PWW_STATUS_PROVISION_REQUIRED 2u
#define PWW_STATUS_PHASE_FAULT 3u
#define PWW_STATUS_WORLD_FAULT 4u
#define PWW_STATUS_INVALID_ARGUMENT 5u
#define PWW_STATUS_ORTHAD_FULL 6u

#define PWW_FRONTIER_OK 0u
#define PWW_FRONTIER_NO_WORK 1u
#define PWW_FRONTIER_PROVISION_REQUIRED 2u
#define PWW_FRONTIER_PARTICIPANT_FAULT 3u
#define PWW_FRONTIER_STALE 4u
#define PWW_FRONTIER_DUPLICATE 5u
#define PWW_FRONTIER_INVALID 6u

typedef struct pww_axis_v0 {
    uint64_t origin_product[QBL_WIDE_MAX_PRODUCT_LIMBS];
    uint64_t current_product[QBL_WIDE_MAX_PRODUCT_LIMBS];
    uint32_t phase_quadrant;
    uint32_t flags;
} pww_axis_v0;

typedef struct pww_phase_v0 {
    qbl_wide_custody_v0 custody;
    uint32_t pair_limb_limit;
    uint32_t axis_count;
    pww_axis_v0 axes[PWW_AXIS_STORAGE];
} pww_phase_v0;

typedef struct pww_cell_v0 {
    pww_phase_v0 phase;
    wc_world_v0 world;
} pww_cell_v0;

typedef struct pww_result_v0 {
    uint32_t status;
    uint32_t qbl_status;
    uint32_t world_status;
    uint32_t world_fault;
    uint32_t primitive;
    uint32_t required_pair_limbs;
    uint32_t accepted_intents;
    uint32_t rejected_requests;
    uint64_t local_commit_id;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pww_result_v0;

typedef struct pww_frontier_work_v0 {
    uint32_t slot;
    uint32_t reserved;
    uint64_t expected_local_commit_id;
    const wc_cause_v0 *causes;
    size_t cause_count;
    const wc_intent_v0 *intents;
    size_t intent_count;
} pww_frontier_work_v0;

typedef struct pww_region_v0 {
    uint64_t coordination_commit_id;
    uint32_t cell_count;
    uint32_t reserved;
    pww_cell_v0 cells[PWW_REGION_MAX_CELLS];
} pww_region_v0;

typedef struct pww_frontier_receipt_v0 {
    uint32_t status;
    uint32_t fault_slot;
    uint32_t participant_status;
    uint32_t required_pair_limbs;
    uint64_t coordination_commit_id;
    uint32_t participant_count;
    uint32_t reserved;
    uint32_t primitives[PWW_REGION_MAX_CELLS];
} pww_frontier_receipt_v0;

uint32_t pww_cell_init(pww_cell_v0 *cell, uint64_t zone_key, uint32_t pair_limb_limit);
uint32_t pww_cell_provision_pair_limbs(pww_cell_v0 *cell, uint32_t new_limit);
pww_result_v0 pww_cell_transact(pww_cell_v0 *cell,
                                const wc_cause_v0 *causes, size_t cause_count,
                                const wc_intent_v0 *intents, size_t intent_count);
uint64_t pww_phase_fingerprint(const pww_phase_v0 *phase);

uint32_t pww_region_init(pww_region_v0 *region, const uint64_t *zone_keys,
                         size_t cell_count, uint32_t pair_limb_limit);
pww_frontier_receipt_v0 pww_region_transact(pww_region_v0 *region,
                                             const pww_frontier_work_v0 *work,
                                             size_t work_count);

#endif
