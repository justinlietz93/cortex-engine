#include "phase_world_cell_v0.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static wc_cause_v0 cause(uint32_t sequence) {
    return wc_external_input(sequence, 0u, 0u);
}

static pwc_transition_result_v0 cause_only(pwc_cell_v0 *cell, uint32_t sequence) {
    wc_cause_v0 admitted = cause(sequence);
    return pwc_cell_transact(cell, &admitted, 1u, NULL, 0u);
}

int main(void) {
    pwc_cell_v0 cell;
    pwc_cell_v0 before;
    pwc_transition_result_v0 result;
    uint64_t before_fingerprint;
    size_t index;

    assert(pwc_cell_init(&cell, 0u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
    before = cell;
    before_fingerprint = pwc_cell_fingerprint(&cell);
    for (index = 0u; index < 1000u; ++index) {
        result = pwc_cell_transact(&cell, NULL, 0u, NULL, 0u);
        assert(result.status == PWC_STATUS_NO_WORK);
        assert(result.primitive == QBL_PRIMITIVE_NONE);
    }
    assert(memcmp(&cell, &before, sizeof(cell)) == 0);
    assert(pwc_cell_fingerprint(&cell) == before_fingerprint);

    {
        wc_cause_v0 admitted = cause(0u);
        wc_intent_v0 spawn = wc_spawn_actor(0u, 100u, 0u);
        result = pwc_cell_transact(&cell, &admitted, 1u, &spawn, 1u);
        assert(result.status == PWC_STATUS_OK);
        assert(result.primitive == QBL_PRIMITIVE_B);
        assert(result.local_commit_id == 1u);
        assert(cell.phase.u == 1u && cell.phase.v == 2u);
        assert(cell.world.accepted_transition_id == 1u);
        assert(cell.world.object_count == 1u);
        assert(cell.world.object_key[0] == 1u);
        assert(cell.world.actor_health[0] == 100u);
    }

    {
        pwc_cell_v0 rollback;
        wc_cause_v0 admitted = cause(0u);
        wc_intent_v0 invalid = wc_replace_kinematics(0u, 999u, 1, 2, 3, 4, 5, 6);
        assert(pwc_cell_init(&rollback, 1u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        before = rollback;
        result = pwc_cell_transact(&rollback, &admitted, 1u, &invalid, 1u);
        assert(result.status == PWC_STATUS_WORLD_FAULT);
        assert(result.world_fault == WC_FAULT_OBJECT_NOT_FOUND);
        assert(result.primitive == QBL_PRIMITIVE_NONE);
        assert(memcmp(&rollback, &before, sizeof(rollback)) == 0);
    }

    {
        pwc_cell_v0 bounded;
        assert(pwc_cell_init(&bounded, 2u, 1u) == PWC_STATUS_OK);
        for (index = 0u; index < 14u; ++index) {
            result = cause_only(&bounded, (uint32_t)index);
            assert(result.status == PWC_STATUS_OK);
        }
        assert(bounded.world.accepted_transition_id == 14u);
        assert(bounded.phase.domain == 0u);
        assert(bounded.phase.local_position == 5u);
        assert(bounded.phase.u == 55u && bounded.phase.v == 89u);
        before = bounded;
        result = cause_only(&bounded, 14u);
        assert(result.status == PWC_STATUS_PHASE_FAULT);
        assert(result.qbl_status == QBL_STATUS_ORTHAD_FULL);
        assert(result.primitive == QBL_PRIMITIVE_NONE);
        assert(memcmp(&bounded, &before, sizeof(bounded)) == 0);
        assert(bounded.world.accepted_transition_id == 14u);
    }

    {
        pwc_cell_v0 fast;
        pwc_cell_v0 slow;
        assert(pwc_cell_init(&fast, 3u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&slow, 4u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        for (index = 0u; index < 5u; ++index) {
            assert(cause_only(&fast, (uint32_t)index).status == PWC_STATUS_OK);
        }
        for (index = 0u; index < 2u; ++index) {
            assert(cause_only(&slow, (uint32_t)index).status == PWC_STATUS_OK);
        }
        before = slow;
        assert(cause_only(&fast, 5u).status == PWC_STATUS_OK);
        assert(memcmp(&slow, &before, sizeof(slow)) == 0);
        assert(fast.world.accepted_transition_id == 6u);
        assert(slow.world.accepted_transition_id == 2u);
        assert(fast.phase.u == 5u && fast.phase.v == 8u);
        assert(fast.phase.local_position == 2u);
        assert(slow.phase.u == 1u && slow.phase.v == 2u);
        assert(slow.phase.local_position == 1u);
    }

    {
        pwc_cell_v0 at_b;
        pwc_cell_v0 at_q;
        wc_cause_v0 admitted;
        wc_intent_v0 spawn;
        pwc_transition_result_v0 b_result;
        pwc_transition_result_v0 q_result;
        assert(pwc_cell_init(&at_b, 5u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&at_q, 6u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(cause_only(&at_q, 0u).status == PWC_STATUS_OK);
        admitted = cause(1u);
        spawn = wc_spawn_actor(0u, 77u, 0u);
        b_result = pwc_cell_transact(&at_b, &admitted, 1u, &spawn, 1u);
        q_result = pwc_cell_transact(&at_q, &admitted, 1u, &spawn, 1u);
        assert(b_result.status == PWC_STATUS_OK && b_result.primitive == QBL_PRIMITIVE_B);
        assert(q_result.status == PWC_STATUS_OK && q_result.primitive == QBL_PRIMITIVE_Q);
        assert(at_b.world.object_count == 1u && at_q.world.object_count == 1u);
        assert(at_b.world.object_key[0] == 1u && at_q.world.object_key[0] == 1u);
        assert(at_b.world.actor_health[0] == 77u && at_q.world.actor_health[0] == 77u);
    }

    printf("CP8 no-work local cell stability: PASS\n");
    printf("CP8 joint Phase+world commit: PASS\n");
    printf("CP8 world-fault and phase-fault rollback: PASS\n");
    printf("CP8 independent local progression depths: PASS\n");
    printf("CP8 primitive receipt has no gameplay interpretation: PASS\n");
    printf("PASS CP8 local-causal Phase world transaction\n");
    return 0;
}
