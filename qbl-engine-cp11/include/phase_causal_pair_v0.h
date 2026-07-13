#ifndef PHASE_CAUSAL_PAIR_V0_H
#define PHASE_CAUSAL_PAIR_V0_H

#include "phase_world_cell_v0.h"

#include <stddef.h>
#include <stdint.h>

#define PCC_STATUS_OK 0u
#define PCC_STATUS_NO_WORK 1u
#define PCC_STATUS_INVALID_ARGUMENT 2u
#define PCC_STATUS_STALE_VERSION 3u
#define PCC_STATUS_PARTICIPANT_WORK_MISSING 4u
#define PCC_STATUS_PARTICIPANT_FAULT 5u
#define PCC_STATUS_COORDINATION_EXHAUSTED 6u

#define PCC_PARTICIPANT_NONE 0u
#define PCC_PARTICIPANT_FIRST 1u
#define PCC_PARTICIPANT_SECOND 2u

typedef struct pcc_coordinator_v0 {
    uint64_t coordination_commit_id;
} pcc_coordinator_v0;

typedef struct pcc_local_work_v0 {
    uint64_t expected_local_commit_id;
    const wc_cause_v0 *causes;
    size_t cause_count;
    const wc_intent_v0 *intents;
    size_t intent_count;
} pcc_local_work_v0;

typedef struct pcc_participant_receipt_v0 {
    uint64_t zone_key;
    uint64_t before_local_commit_id;
    uint64_t after_local_commit_id;
    uint32_t primitive;
    uint32_t accepted_intents;
    uint32_t rejected_requests;
    uint32_t reserved;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pcc_participant_receipt_v0;

typedef struct pcc_pair_receipt_v0 {
    uint32_t status;
    uint32_t fault_participant;
    uint32_t participant_status;
    uint32_t participant_qbl_status;
    uint32_t participant_world_status;
    uint32_t participant_world_fault;
    uint32_t reserved0;
    uint32_t reserved1;
    uint64_t coordination_commit_id;
    pcc_participant_receipt_v0 first;
    pcc_participant_receipt_v0 second;
} pcc_pair_receipt_v0;

void pcc_coordinator_init(pcc_coordinator_v0 *coordinator);

pcc_pair_receipt_v0 pcc_transact_pair(
    pcc_coordinator_v0 *coordinator,
    pwc_cell_v0 *left,
    const pcc_local_work_v0 *left_work,
    pwc_cell_v0 *right,
    const pcc_local_work_v0 *right_work);

#endif
