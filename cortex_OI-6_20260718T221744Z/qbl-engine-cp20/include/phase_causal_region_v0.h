#ifndef PHASE_CAUSAL_REGION_V0_H
#define PHASE_CAUSAL_REGION_V0_H

#include "phase_world_cell_v0.h"

#include <stddef.h>
#include <stdint.h>

#define PCR_MAX_CELLS 8u

#define PCR_STATUS_OK 0u
#define PCR_STATUS_NO_WORK 1u
#define PCR_STATUS_INVALID_ARGUMENT 2u
#define PCR_STATUS_STALE_VERSION 3u
#define PCR_STATUS_PARTICIPANT_WORK_MISSING 4u
#define PCR_STATUS_PARTICIPANT_FAULT 5u
#define PCR_STATUS_COORDINATION_EXHAUSTED 6u
#define PCR_STATUS_DUPLICATE_PARTICIPANT 7u
#define PCR_STATUS_INVALID_SLOT 8u
#define PCR_STATUS_DUPLICATE_ZONE 9u

typedef struct pcr_region_v0 {
    uint64_t coordination_commit_id;
    uint32_t cell_count;
    uint32_t reserved;
    pwc_cell_v0 cells[PCR_MAX_CELLS];
} pcr_region_v0;

typedef struct pcr_frontier_work_v0 {
    uint32_t slot;
    uint32_t reserved;
    uint64_t expected_local_commit_id;
    const wc_cause_v0 *causes;
    size_t cause_count;
    const wc_intent_v0 *intents;
    size_t intent_count;
} pcr_frontier_work_v0;

typedef struct pcr_participant_receipt_v0 {
    uint32_t slot;
    uint32_t primitive;
    uint64_t zone_key;
    uint64_t before_local_commit_id;
    uint64_t after_local_commit_id;
    uint32_t accepted_intents;
    uint32_t rejected_requests;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pcr_participant_receipt_v0;

typedef struct pcr_frontier_receipt_v0 {
    uint32_t status;
    uint32_t fault_slot;
    uint32_t participant_status;
    uint32_t participant_qbl_status;
    uint32_t participant_world_status;
    uint32_t participant_world_fault;
    uint32_t participant_count;
    uint32_t reserved;
    uint64_t coordination_commit_id;
    pcr_participant_receipt_v0 participants[PCR_MAX_CELLS];
} pcr_frontier_receipt_v0;

uint32_t pcr_region_init(
    pcr_region_v0 *region,
    const uint64_t *zone_keys,
    size_t cell_count,
    uint64_t axis_capacity);

pcr_frontier_receipt_v0 pcr_transact_frontier(
    pcr_region_v0 *region,
    const pcr_frontier_work_v0 *work,
    size_t work_count);

#endif
