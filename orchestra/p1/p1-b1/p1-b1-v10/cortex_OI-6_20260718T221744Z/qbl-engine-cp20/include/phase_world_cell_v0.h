#ifndef PHASE_WORLD_CELL_V0_H
#define PHASE_WORLD_CELL_V0_H

#include "qbl_abi.h"
#include "world_core_v0.h"

#include <stddef.h>
#include <stdint.h>

#define PWC_PHASE_AXIS_STORAGE 8u

#define PWC_STATUS_OK 0u
#define PWC_STATUS_NO_WORK 1u
#define PWC_STATUS_PHASE_FAULT 2u
#define PWC_STATUS_WORLD_FAULT 3u
#define PWC_STATUS_INVALID_ARGUMENT 4u

/*
 * Phase-local state is authoritative through axis_count only.
 * axis_capacity is provisioning metadata and may be smaller than the inline
 * storage ceiling to exercise deterministic capacity failure paths.
 */
typedef struct pwc_phase_local_v0 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
    uint64_t axis_capacity;
    uint64_t axis_count;
    qbl_orthad_axis_u128 axes[PWC_PHASE_AXIS_STORAGE];
} pwc_phase_local_v0;

typedef struct pwc_cell_v0 {
    pwc_phase_local_v0 phase;
    wc_world_v0 world;
} pwc_cell_v0;

typedef struct pwc_transition_result_v0 {
    uint32_t status;
    uint32_t qbl_status;
    uint32_t world_status;
    uint32_t world_fault;
    uint32_t primitive;
    uint32_t accepted_intents;
    uint32_t rejected_requests;
    uint32_t reserved;
    uint64_t local_commit_id;
    uint64_t phase_fingerprint;
    uint64_t world_fingerprint;
} pwc_transition_result_v0;

uint32_t pwc_cell_init(pwc_cell_v0 *cell, uint64_t zone_key, uint64_t axis_capacity);

pwc_transition_result_v0 pwc_cell_transact(
    pwc_cell_v0 *cell,
    const wc_cause_v0 *causes,
    size_t cause_count,
    const wc_intent_v0 *intents,
    size_t intent_count);

uint64_t pwc_phase_fingerprint(const pwc_phase_local_v0 *phase);
uint64_t pwc_cell_fingerprint(const pwc_cell_v0 *cell);

#endif
