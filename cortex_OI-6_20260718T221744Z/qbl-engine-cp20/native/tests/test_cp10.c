#include "phase_causal_region_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static wc_cause_v0 cause(uint32_t sequence) {
    return wc_external_input(sequence, 0u, 0u);
}

static pcr_frontier_work_v0 frontier_work(
    uint32_t slot,
    uint64_t expected,
    const wc_cause_v0 *causes,
    size_t cause_count,
    const wc_intent_v0 *intents,
    size_t intent_count) {
    pcr_frontier_work_v0 value;
    memset(&value, 0, sizeof(value));
    value.slot = slot;
    value.expected_local_commit_id = expected;
    value.causes = causes;
    value.cause_count = cause_count;
    value.intents = intents;
    value.intent_count = intent_count;
    return value;
}

static void init_region(pcr_region_v0 *region) {
    const uint64_t zones[5] = {10u, 20u, 30u, 40u, 50u};
    assert(pcr_region_init(region, zones, 5u, PWC_PHASE_AXIS_STORAGE) == PCR_STATUS_OK);
}

static void advance(pcr_region_v0 *region, uint32_t slot, uint32_t count) {
    uint32_t sequence;
    for (sequence = 0u; sequence < count; ++sequence) {
        wc_cause_v0 admitted = cause(sequence);
        pwc_transition_result_v0 result = pwc_cell_transact(
            &region->cells[slot], &admitted, 1u, NULL, 0u);
        assert(result.status == PWC_STATUS_OK);
    }
}

int main(void) {
    {
        pcr_region_v0 region;
        pcr_region_v0 before;
        pcr_frontier_work_v0 work[2];
        pcr_frontier_receipt_v0 receipt;
        init_region(&region);
        before = region;
        work[0] = frontier_work(3u, 0u, NULL, 0u, NULL, 0u);
        work[1] = frontier_work(1u, 0u, NULL, 0u, NULL, 0u);
        receipt = pcr_transact_frontier(&region, work, 2u);
        assert(receipt.status == PCR_STATUS_NO_WORK);
        assert(receipt.coordination_commit_id == 0u);
        assert(memcmp(&region, &before, sizeof(region)) == 0);
    }

    {
        pcr_region_v0 region;
        pcr_frontier_work_v0 work[4];
        pcr_frontier_receipt_v0 receipt;
        wc_cause_v0 causes[4];
        wc_intent_v0 intents[4];
        uint32_t index;
        init_region(&region);
        advance(&region, 1u, 1u);
        advance(&region, 2u, 3u);
        advance(&region, 3u, 14u);
        for (index = 0u; index < 4u; ++index) {
            causes[index] = cause(100u + index);
            intents[index] = wc_spawn_actor(100u + index, (uint16_t)(61u + index), 0u);
        }
        work[0] = frontier_work(3u, 14u, &causes[3], 1u, &intents[3], 1u);
        work[1] = frontier_work(0u, 0u, &causes[0], 1u, &intents[0], 1u);
        work[2] = frontier_work(2u, 3u, &causes[2], 1u, &intents[2], 1u);
        work[3] = frontier_work(1u, 1u, &causes[1], 1u, &intents[1], 1u);
        receipt = pcr_transact_frontier(&region, work, 4u);
        assert(receipt.status == PCR_STATUS_OK);
        assert(receipt.coordination_commit_id == 1u);
        assert(receipt.participant_count == 4u);
        assert(receipt.participants[0].slot == 0u);
        assert(receipt.participants[1].slot == 1u);
        assert(receipt.participants[2].slot == 2u);
        assert(receipt.participants[3].slot == 3u);
        assert(receipt.participants[0].primitive == QBL_PRIMITIVE_B);
        assert(receipt.participants[1].primitive == QBL_PRIMITIVE_Q);
        assert(receipt.participants[2].primitive == QBL_PRIMITIVE_B);
        assert(receipt.participants[3].primitive == QBL_PRIMITIVE_L);
        for (index = 0u; index < 4u; ++index) {
            assert(region.cells[index].world.actor_health[0] == (uint16_t)(61u + index));
        }
    }

    {
        pcr_region_v0 first;
        pcr_region_v0 second;
        pcr_frontier_work_v0 ordered[4];
        pcr_frontier_work_v0 permuted[4];
        pcr_frontier_receipt_v0 first_receipt;
        pcr_frontier_receipt_v0 second_receipt;
        wc_cause_v0 causes[4];
        uint32_t index;
        init_region(&first);
        second = first;
        for (index = 0u; index < 4u; ++index) causes[index] = cause(index);
        ordered[0] = frontier_work(0u, 0u, &causes[0], 1u, NULL, 0u);
        ordered[1] = frontier_work(1u, 0u, &causes[1], 1u, NULL, 0u);
        ordered[2] = frontier_work(2u, 0u, &causes[2], 1u, NULL, 0u);
        ordered[3] = frontier_work(3u, 0u, &causes[3], 1u, NULL, 0u);
        permuted[0] = ordered[3];
        permuted[1] = ordered[1];
        permuted[2] = ordered[0];
        permuted[3] = ordered[2];
        first_receipt = pcr_transact_frontier(&first, permuted, 4u);
        second_receipt = pcr_transact_frontier(&second, ordered, 4u);
        assert(first_receipt.status == PCR_STATUS_OK);
        assert(second_receipt.status == PCR_STATUS_OK);
        assert(memcmp(&first_receipt, &second_receipt, sizeof(first_receipt)) == 0);
        assert(memcmp(&first, &second, sizeof(first)) == 0);
    }

    {
        pcr_region_v0 region;
        pcr_region_v0 before;
        pcr_frontier_work_v0 work[3];
        pcr_frontier_receipt_v0 receipt;
        wc_cause_v0 causes[3] = {cause(0u), cause(1u), cause(2u)};
        wc_intent_v0 valid0 = wc_spawn_actor(0u, 100u, 0u);
        wc_intent_v0 valid1 = wc_spawn_actor(1u, 100u, 0u);
        wc_intent_v0 invalid = wc_apply_health_delta(2u, 999u, -1);
        init_region(&region);
        before = region;
        work[0] = frontier_work(0u, 0u, &causes[0], 1u, &valid0, 1u);
        work[1] = frontier_work(1u, 0u, &causes[1], 1u, &valid1, 1u);
        work[2] = frontier_work(2u, 0u, &causes[2], 1u, &invalid, 1u);
        receipt = pcr_transact_frontier(&region, work, 3u);
        assert(receipt.status == PCR_STATUS_PARTICIPANT_FAULT);
        assert(receipt.fault_slot == 2u);
        assert(receipt.participant_world_fault == WC_FAULT_OBJECT_NOT_FOUND);
        assert(memcmp(&region, &before, sizeof(region)) == 0);
    }

    {
        pcr_region_v0 region;
        pcr_region_v0 before;
        pcr_frontier_work_v0 work[2];
        pcr_frontier_receipt_v0 receipt;
        wc_cause_v0 causes[2] = {cause(0u), cause(1u)};
        init_region(&region);
        before = region;
        work[0] = frontier_work(0u, 1u, &causes[0], 1u, NULL, 0u);
        work[1] = frontier_work(1u, 0u, &causes[1], 1u, NULL, 0u);
        receipt = pcr_transact_frontier(&region, work, 2u);
        assert(receipt.status == PCR_STATUS_STALE_VERSION);
        assert(receipt.fault_slot == 0u);
        assert(memcmp(&region, &before, sizeof(region)) == 0);
    }

    {
        pcr_region_v0 first;
        pcr_region_v0 second;
        pwc_cell_v0 inactive_before;
        pcr_frontier_work_v0 left[2];
        pcr_frontier_work_v0 right[2];
        wc_cause_v0 causes[4] = {cause(0u), cause(1u), cause(2u), cause(3u)};
        init_region(&first);
        second = first;
        inactive_before = first.cells[4];
        left[0] = frontier_work(0u, 0u, &causes[0], 1u, NULL, 0u);
        left[1] = frontier_work(1u, 0u, &causes[1], 1u, NULL, 0u);
        right[0] = frontier_work(2u, 0u, &causes[2], 1u, NULL, 0u);
        right[1] = frontier_work(3u, 0u, &causes[3], 1u, NULL, 0u);
        assert(pcr_transact_frontier(&first, left, 2u).status == PCR_STATUS_OK);
        assert(pcr_transact_frontier(&first, right, 2u).status == PCR_STATUS_OK);
        assert(pcr_transact_frontier(&second, right, 2u).status == PCR_STATUS_OK);
        assert(pcr_transact_frontier(&second, left, 2u).status == PCR_STATUS_OK);
        assert(memcmp(&first, &second, sizeof(first)) == 0);
        assert(first.coordination_commit_id == 2u);
        assert(memcmp(&first.cells[4], &inactive_before, sizeof(inactive_before)) == 0);
    }

    {
        pcr_region_v0 region;
        pcr_region_v0 before;
        pcr_frontier_work_v0 work[2];
        pcr_frontier_receipt_v0 receipt;
        wc_cause_v0 causes[2] = {cause(0u), cause(1u)};
        init_region(&region);
        before = region;
        work[0] = frontier_work(0u, 0u, &causes[0], 1u, NULL, 0u);
        work[1] = frontier_work(0u, 0u, &causes[1], 1u, NULL, 0u);
        receipt = pcr_transact_frontier(&region, work, 2u);
        assert(receipt.status == PCR_STATUS_DUPLICATE_PARTICIPANT);
        assert(receipt.fault_slot == 0u);
        assert(memcmp(&region, &before, sizeof(region)) == 0);
    }

    printf("CP10 regional no-work stability: PASS\n");
    printf("CP10 four-cell autonomous B/Q/B/L frontier: PASS\n");
    printf("CP10 canonical participant ordering: PASS\n");
    printf("CP10 stale/fault rollback across entire frontier: PASS\n");
    printf("CP10 disjoint frontier commutativity: PASS\n");
    printf("CP10 inactive-cell isolation and duplicate rejection: PASS\n");
    printf("PASS CP10 bounded regional active-frontier transaction\n");
    return 0;
}
