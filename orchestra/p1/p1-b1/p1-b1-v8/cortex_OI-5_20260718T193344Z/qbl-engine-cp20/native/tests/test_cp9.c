#include "phase_causal_pair_v0.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static wc_cause_v0 cause(uint32_t sequence) {
    return wc_external_input(sequence, 0u, 0u);
}

static pcc_local_work_v0 work(
    uint64_t expected,
    const wc_cause_v0 *causes,
    size_t cause_count,
    const wc_intent_v0 *intents,
    size_t intent_count) {
    pcc_local_work_v0 value;
    value.expected_local_commit_id = expected;
    value.causes = causes;
    value.cause_count = cause_count;
    value.intents = intents;
    value.intent_count = intent_count;
    return value;
}

static pwc_transition_result_v0 advance_one(pwc_cell_v0 *cell, uint32_t sequence) {
    wc_cause_v0 admitted = cause(sequence);
    return pwc_cell_transact(cell, &admitted, 1u, NULL, 0u);
}

int main(void) {
    pcc_coordinator_v0 coordinator;
    pwc_cell_v0 left;
    pwc_cell_v0 right;
    pwc_cell_v0 before_left;
    pwc_cell_v0 before_right;
    pcc_pair_receipt_v0 receipt;

    pcc_coordinator_init(&coordinator);
    assert(pwc_cell_init(&left, 10u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
    assert(pwc_cell_init(&right, 20u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);

    {
        pcc_local_work_v0 empty = work(0u, NULL, 0u, NULL, 0u);
        before_left = left;
        before_right = right;
        receipt = pcc_transact_pair(&coordinator, &left, &empty, &right, &empty);
        assert(receipt.status == PCC_STATUS_NO_WORK);
        assert(coordinator.coordination_commit_id == 0u);
        assert(memcmp(&left, &before_left, sizeof(left)) == 0);
        assert(memcmp(&right, &before_right, sizeof(right)) == 0);
    }

    {
        wc_cause_v0 left_cause = cause(0u);
        wc_cause_v0 right_cause = cause(1u);
        wc_intent_v0 left_spawn = wc_spawn_actor(0u, 91u, 0u);
        wc_intent_v0 right_spawn = wc_spawn_actor(1u, 73u, 0u);
        pcc_local_work_v0 left_work;
        pcc_local_work_v0 right_work;

        assert(advance_one(&right, 0u).status == PWC_STATUS_OK);
        left_work = work(0u, &left_cause, 1u, &left_spawn, 1u);
        right_work = work(1u, &right_cause, 1u, &right_spawn, 1u);
        receipt = pcc_transact_pair(
            &coordinator,
            &left,
            &left_work,
            &right,
            &right_work);
        assert(receipt.status == PCC_STATUS_OK);
        assert(receipt.coordination_commit_id == 1u);
        assert(receipt.first.zone_key == 10u);
        assert(receipt.second.zone_key == 20u);
        assert(receipt.first.primitive == QBL_PRIMITIVE_B);
        assert(receipt.second.primitive == QBL_PRIMITIVE_Q);
        assert(left.world.accepted_transition_id == 1u);
        assert(right.world.accepted_transition_id == 2u);
        assert(left.world.actor_health[0] == 91u);
        assert(right.world.actor_health[0] == 73u);
    }

    {
        pcc_coordinator_v0 rollback_coordinator;
        pwc_cell_v0 a;
        pwc_cell_v0 b;
        wc_cause_v0 a_cause = cause(0u);
        wc_cause_v0 b_cause = cause(0u);
        wc_intent_v0 valid = wc_spawn_actor(0u, 100u, 0u);
        wc_intent_v0 invalid = wc_apply_health_delta(0u, 999u, -1);
        pcc_local_work_v0 a_work = work(0u, &a_cause, 1u, &valid, 1u);
        pcc_local_work_v0 b_work = work(0u, &b_cause, 1u, &invalid, 1u);

        pcc_coordinator_init(&rollback_coordinator);
        assert(pwc_cell_init(&a, 30u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&b, 40u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        before_left = a;
        before_right = b;
        receipt = pcc_transact_pair(
            &rollback_coordinator,
            &a,
            &a_work,
            &b,
            &b_work);
        assert(receipt.status == PCC_STATUS_PARTICIPANT_FAULT);
        assert(receipt.fault_participant == PCC_PARTICIPANT_SECOND);
        assert(receipt.participant_world_fault == WC_FAULT_OBJECT_NOT_FOUND);
        assert(memcmp(&a, &before_left, sizeof(a)) == 0);
        assert(memcmp(&b, &before_right, sizeof(b)) == 0);
        assert(rollback_coordinator.coordination_commit_id == 0u);
    }

    {
        pcc_coordinator_v0 stale_coordinator;
        pwc_cell_v0 a;
        pwc_cell_v0 b;
        wc_cause_v0 a_cause = cause(0u);
        wc_cause_v0 b_cause = cause(0u);
        pcc_local_work_v0 a_work = work(1u, &a_cause, 1u, NULL, 0u);
        pcc_local_work_v0 b_work = work(0u, &b_cause, 1u, NULL, 0u);

        pcc_coordinator_init(&stale_coordinator);
        assert(pwc_cell_init(&a, 50u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&b, 60u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        before_left = a;
        before_right = b;
        receipt = pcc_transact_pair(
            &stale_coordinator,
            &a,
            &a_work,
            &b,
            &b_work);
        assert(receipt.status == PCC_STATUS_STALE_VERSION);
        assert(receipt.fault_participant == PCC_PARTICIPANT_FIRST);
        assert(memcmp(&a, &before_left, sizeof(a)) == 0);
        assert(memcmp(&b, &before_right, sizeof(b)) == 0);
    }

    {
        pcc_coordinator_v0 c1;
        pcc_coordinator_v0 c2;
        pwc_cell_v0 a1;
        pwc_cell_v0 b1;
        pwc_cell_v0 a2;
        pwc_cell_v0 b2;
        wc_cause_v0 ca = cause(0u);
        wc_cause_v0 cb = cause(0u);
        wc_intent_v0 ia = wc_spawn_actor(0u, 51u, 0u);
        wc_intent_v0 ib = wc_spawn_actor(0u, 52u, 0u);
        pcc_local_work_v0 wa = work(0u, &ca, 1u, &ia, 1u);
        pcc_local_work_v0 wb = work(0u, &cb, 1u, &ib, 1u);
        pcc_pair_receipt_v0 r1;
        pcc_pair_receipt_v0 r2;

        pcc_coordinator_init(&c1);
        pcc_coordinator_init(&c2);
        assert(pwc_cell_init(&a1, 70u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&b1, 80u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        a2 = a1;
        b2 = b1;
        r1 = pcc_transact_pair(&c1, &a1, &wa, &b1, &wb);
        r2 = pcc_transact_pair(&c2, &b2, &wb, &a2, &wa);
        assert(r1.status == PCC_STATUS_OK && r2.status == PCC_STATUS_OK);
        assert(memcmp(&r1, &r2, sizeof(r1)) == 0);
        assert(memcmp(&a1, &a2, sizeof(a1)) == 0);
        assert(memcmp(&b1, &b2, sizeof(b1)) == 0);
    }

    {
        pcc_coordinator_v0 scoped_a;
        pcc_coordinator_v0 scoped_b;
        pwc_cell_v0 a;
        pwc_cell_v0 b;
        pwc_cell_v0 c;
        pwc_cell_v0 d;
        pwc_cell_v0 untouched;
        wc_cause_v0 ca = cause(0u);
        wc_cause_v0 cb = cause(0u);
        wc_cause_v0 cc = cause(0u);
        wc_cause_v0 cd = cause(0u);
        pcc_local_work_v0 wa = work(0u, &ca, 1u, NULL, 0u);
        pcc_local_work_v0 wb = work(0u, &cb, 1u, NULL, 0u);
        pcc_local_work_v0 wc = work(0u, &cc, 1u, NULL, 0u);
        pcc_local_work_v0 wd = work(0u, &cd, 1u, NULL, 0u);

        pcc_coordinator_init(&scoped_a);
        pcc_coordinator_init(&scoped_b);
        assert(pwc_cell_init(&a, 90u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&b, 100u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&c, 110u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&d, 120u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        assert(pwc_cell_init(&untouched, 130u, PWC_PHASE_AXIS_STORAGE) == PWC_STATUS_OK);
        before_left = untouched;
        assert(pcc_transact_pair(&scoped_a, &a, &wa, &b, &wb).status == PCC_STATUS_OK);
        assert(pcc_transact_pair(&scoped_b, &c, &wc, &d, &wd).status == PCC_STATUS_OK);
        assert(scoped_a.coordination_commit_id == 1u);
        assert(scoped_b.coordination_commit_id == 1u);
        assert(memcmp(&untouched, &before_left, sizeof(untouched)) == 0);
    }

    printf("CP9 pair no-work stability: PASS\n");
    printf("CP9 canonical two-cell commit with autonomous B/Q: PASS\n");
    printf("CP9 participant fault rolls back both cells: PASS\n");
    printf("CP9 stale-version rejection precedes local mutation: PASS\n");
    printf("CP9 participant-order invariance and scoped coordination IDs: PASS\n");
    printf("PASS CP9 hierarchical causal pair coordination\n");
    return 0;
}
