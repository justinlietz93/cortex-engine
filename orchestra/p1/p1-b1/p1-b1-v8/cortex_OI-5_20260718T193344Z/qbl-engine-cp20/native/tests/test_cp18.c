#include "phase_route_custody_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const uint64_t ZONES[3] = {
    UINT64_C(4611688217451692032),
    UINT64_C(4611688217451692033),
    UINT64_C(4611688217451692034)
};

static prt_route_v0 route_ready(uint32_t pair_limit, uint16_t health) {
    prt_route_v0 route;
    prt_receipt_v0 receipt;
    assert(prt_route_init(&route, 71u, 9001u, ZONES, 3u, pair_limit) == PRT_STATUS_OK);
    receipt = prt_bootstrap(&route, 100u, 1u, health);
    assert(receipt.status == PRT_STATUS_OK);
    assert(receipt.source_primitive != 0u);
    assert(route.bootstrapped == 1u);
    assert(route.active_index == 0u);
    assert(route.slots[0].cell.world.object_count == 1u);
    return route;
}

static uint16_t active_health(const prt_route_v0 *route) {
    int slot = wc_world_resolve(&route->slots[route->active_index].cell.world,
                                route->actor_key);
    assert(slot >= 0);
    return route->slots[route->active_index].cell.world.actor_health[slot];
}

static void test_independent_residency_and_multizone_route(void) {
    prt_route_v0 route = route_ready(4u, 91u);
    prt_receipt_v0 receipt;
    uint64_t active_before = route.slots[0].cell.world.accepted_transition_id;
    uint64_t slot2_phase = pww_phase_fingerprint(&route.slots[2].cell.phase);
    uint64_t slot2_world = wc_world_fingerprint(&route.slots[2].cell.world);

    receipt = prt_evict_slot(&route, 2u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.slots[2].resident == 0u);
    assert(route.slots[0].cell.world.accepted_transition_id == active_before);

    receipt = prt_handoff(&route, 201u, 1u,
                          route.slots[0].cell.world.accepted_transition_id,
                          route.slots[1].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.active_index == 1u);
    assert(active_health(&route) == 91u);
    assert(route.slots[0].cell.world.object_count == 0u);
    assert(route.slots[1].cell.world.object_count == 1u);

    receipt = prt_advance_active(&route, 2u, 11u, 22u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.slots[2].resident == 0u);

    receipt = prt_restore_slot(&route, 2u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.slots[2].resident == 1u);
    assert(pww_phase_fingerprint(&route.slots[2].cell.phase) == slot2_phase);
    assert(wc_world_fingerprint(&route.slots[2].cell.world) == slot2_world);

    receipt = prt_handoff(&route, 202u, 2u,
                          route.slots[1].cell.world.accepted_transition_id,
                          route.slots[2].cell.world.accepted_transition_id,
                          3u, 1u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.route_commit_id == 2u);
    assert(route.active_index == 2u);
    assert(active_health(&route) == 91u);
    assert(route.slots[1].cell.world.object_count == 0u);

    assert(prt_evict_slot(&route, 0u).status == PRT_STATUS_OK);
    assert(prt_evict_slot(&route, 1u).status == PRT_STATUS_OK);
    assert(route.slots[0].resident == 0u);
    assert(route.slots[1].resident == 0u);
    assert(route.slots[2].resident == 1u);
    assert(prt_advance_active(&route, 2u, 33u, 44u).status == PRT_STATUS_OK);
    assert(route.slots[0].resident == 0u && route.slots[1].resident == 0u);
    puts("CP18 bounded route advances with nonactive members nonresident: PASS");
}

static void test_stale_and_nonparticipant_isolation(void) {
    prt_route_v0 route = route_ready(4u, 77u);
    prt_route_v0 before = route;
    prt_receipt_v0 receipt;
    uint64_t slot2_phase = pww_phase_fingerprint(&route.slots[2].cell.phase);
    uint64_t slot2_world = wc_world_fingerprint(&route.slots[2].cell.world);

    receipt = prt_handoff(&route, 301u, 1u,
                          route.slots[0].cell.world.accepted_transition_id + 1u,
                          route.slots[1].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PRT_STATUS_STALE_VERSION);
    assert(memcmp(&route, &before, sizeof(route)) == 0);

    receipt = prt_handoff(&route, 301u, 1u,
                          route.slots[0].cell.world.accepted_transition_id,
                          route.slots[1].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(pww_phase_fingerprint(&route.slots[2].cell.phase) == slot2_phase);
    assert(wc_world_fingerprint(&route.slots[2].cell.world) == slot2_world);
    puts("CP18 stale guard and nonparticipant isolation: PASS");
}

static void test_corrupt_snapshot_atomicity(void) {
    prt_route_v0 route = route_ready(4u, 88u);
    prt_route_v0 before;
    prt_receipt_v0 receipt;
    assert(prt_evict_slot(&route, 2u).status == PRT_STATUS_OK);
    route.slots[2].snapshot[9] ^= 0x40u;
    before = route;
    receipt = prt_restore_slot(&route, 2u);
    assert(receipt.status == PRT_STATUS_SNAPSHOT_FAILURE);
    assert(memcmp(&route, &before, sizeof(route)) == 0);
    assert(route.slots[2].resident == 0u);
    puts("CP18 corrupt retained-slot snapshot rejection is atomic: PASS");
}

static void test_provisioning_rollback_and_retry(void) {
    prt_route_v0 route = route_ready(1u, 66u);
    prt_route_v0 before;
    prt_receipt_v0 receipt;
    uint32_t sequence;
    for (sequence = 2u; sequence <= 154u; ++sequence) {
        receipt = prt_advance_active(&route, sequence, sequence, 0u);
        assert(receipt.status == PRT_STATUS_OK);
    }
    before = route;
    receipt = prt_handoff(&route, 401u, 1u,
                          route.slots[0].cell.world.accepted_transition_id,
                          route.slots[1].cell.world.accepted_transition_id,
                          155u, 1u);
    assert(receipt.status == PRT_STATUS_PROVISION_REQUIRED);
    assert(receipt.fault_participant == PRT_PARTICIPANT_SOURCE);
    assert(receipt.required_pair_limbs == 2u);
    assert(memcmp(&route, &before, sizeof(route)) == 0);
    assert(prt_provision_slot_pair_limbs(&route, 0u, 2u) == PRT_STATUS_OK);
    receipt = prt_handoff(&route, 401u, 1u,
                          route.slots[0].cell.world.accepted_transition_id,
                          route.slots[1].cell.world.accepted_transition_id,
                          155u, 1u);
    assert(receipt.status == PRT_STATUS_OK);
    assert(route.route_commit_id == 1u);
    assert(route.active_index == 1u);
    assert(active_health(&route) == 66u);
    puts("CP18 provisioning fault rolls back route and retries same cause: PASS");
}

static void test_duplicate_and_replay(void) {
    prt_route_v0 left = route_ready(4u, 91u);
    prt_route_v0 right = route_ready(4u, 91u);
    prt_route_v0 before_duplicate;
    prt_receipt_v0 receipt;

    assert(prt_evict_slot(&left, 2u).status == PRT_STATUS_OK);
    assert(prt_evict_slot(&right, 2u).status == PRT_STATUS_OK);
    assert(prt_handoff(&left, 501u, 1u,
                       left.slots[0].cell.world.accepted_transition_id,
                       left.slots[1].cell.world.accepted_transition_id,
                       2u, 1u).status == PRT_STATUS_OK);
    assert(prt_handoff(&right, 501u, 1u,
                       right.slots[0].cell.world.accepted_transition_id,
                       right.slots[1].cell.world.accepted_transition_id,
                       2u, 1u).status == PRT_STATUS_OK);
    before_duplicate = left;
    receipt = prt_handoff(&left, 501u, 1u,
                          left.slots[1].cell.world.accepted_transition_id,
                          left.slots[1].cell.world.accepted_transition_id,
                          2u, 1u);
    assert(receipt.status == PRT_STATUS_DUPLICATE_IGNORED);
    assert(memcmp(&left, &before_duplicate, sizeof(left)) == 0);

    assert(prt_advance_active(&left, 2u, 7u, 8u).status == PRT_STATUS_OK);
    assert(prt_advance_active(&right, 2u, 7u, 8u).status == PRT_STATUS_OK);
    assert(prt_restore_slot(&left, 2u).status == PRT_STATUS_OK);
    assert(prt_restore_slot(&right, 2u).status == PRT_STATUS_OK);
    assert(prt_handoff(&left, 502u, 2u,
                       left.slots[1].cell.world.accepted_transition_id,
                       left.slots[2].cell.world.accepted_transition_id,
                       3u, 1u).status == PRT_STATUS_OK);
    assert(prt_handoff(&right, 502u, 2u,
                       right.slots[1].cell.world.accepted_transition_id,
                       right.slots[2].cell.world.accepted_transition_id,
                       3u, 1u).status == PRT_STATUS_OK);
    assert(prt_route_fingerprint(&left) == prt_route_fingerprint(&right));
    assert(memcmp(&left, &right, sizeof(left)) == 0);
    puts("CP18 duplicate handoff idempotence and deterministic replay: PASS");
}

int main(void) {
    test_independent_residency_and_multizone_route();
    test_stale_and_nonparticipant_isolation();
    test_corrupt_snapshot_atomicity();
    test_provisioning_rollback_and_retry();
    test_duplicate_and_replay();
    puts("PASS CP18 retained multi-zone route custody");
    return 0;
}
