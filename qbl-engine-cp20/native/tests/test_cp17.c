#include "phase_return_journey_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static pc_completion_input_v0 ready_completion(
    const pt_streamed_traversal_v0 *traversal,
    uint64_t hash) {
    pc_completion_input_v0 input;
    memset(&input, 0, sizeof(input));
    input.effect_id = traversal->stream_effect_id;
    input.asset_key = traversal->destination_asset_key;
    input.content_version = traversal->content_version;
    input.variant = traversal->variant;
    input.result = PC_RESULT_READY;
    input.content_hash = hash;
    input.byte_length = 8192u;
    return input;
}

static pt_streamed_traversal_v0 completed_traversal(uint32_t destination_limit,
                                                     uint16_t health,
                                                     uint64_t hash) {
    pt_streamed_traversal_v0 traversal;
    pc_completion_input_v0 input;
    pc_admission_receipt_v0 admission;
    assert(pt_traversal_init(&traversal, 7u, 9001u, 1000u, 1001u,
                             200u, 4u, 0u, 4u, destination_limit) == PT_STATUS_OK);
    assert(pt_bootstrap_source(&traversal, 1u, health).status == PT_STATUS_OK);
    assert(pt_request_destination(&traversal, 1u).status == PT_STATUS_OK);
    input = ready_completion(&traversal, hash);
    admission = pt_admit_completion(&traversal, &input);
    assert(admission.status == PC_STATUS_ACCEPTED);
    assert(pt_traverse(&traversal, admission.record.admission_id, 2u, 2u).status ==
           PT_STATUS_OK);
    return traversal;
}

int main(void) {
    {
        pt_streamed_traversal_v0 outbound = completed_traversal(4u, 91u, 0xaau);
        prj_return_journey_v0 journey;
        uint64_t origin_phase;
        uint64_t origin_world;
        uint64_t active_phase;
        uint64_t active_world;
        uint64_t active_commit;
        prj_receipt_v0 evicted;
        prj_receipt_v0 advanced;
        prj_receipt_v0 restored;
        prj_receipt_v0 returned;
        int slot;

        assert(prj_init_from_completed_traversal(&journey, &outbound) == PRJ_STATUS_OK);
        origin_phase = pww_phase_fingerprint(&journey.origin.phase);
        origin_world = wc_world_fingerprint(&journey.origin.world);
        active_phase = pww_phase_fingerprint(&journey.active.phase);
        active_world = wc_world_fingerprint(&journey.active.world);
        active_commit = journey.active.world.accepted_transition_id;

        evicted = prj_evict_origin(&journey);
        assert(evicted.status == PRJ_STATUS_OK);
        assert(journey.origin_resident == 0u);
        assert(journey.origin_evicted == 1u);
        assert(journey.origin_snapshot_bytes > 0u);
        assert(pww_phase_fingerprint(&journey.active.phase) == active_phase);
        assert(wc_world_fingerprint(&journey.active.world) == active_world);

        advanced = prj_advance_active(&journey, 3u, 11u, 22u);
        assert(advanced.status == PRJ_STATUS_OK);
        assert(journey.active.world.accepted_transition_id == active_commit + 1u);
        assert(journey.origin_resident == 0u);

        restored = prj_restore_origin(&journey);
        assert(restored.status == PRJ_STATUS_OK);
        assert(journey.origin_resident == 1u);
        assert(journey.origin_evicted == 0u);
        assert(journey.origin_snapshot_bytes == 0u);
        assert(pww_phase_fingerprint(&journey.origin.phase) == origin_phase);
        assert(wc_world_fingerprint(&journey.origin.world) == origin_world);

        returned = prj_return_to_origin(&journey, 77u, 4u, 3u);
        assert(returned.status == PRJ_STATUS_OK);
        assert(returned.active_primitive != 0u);
        assert(returned.origin_primitive != 0u);
        assert(returned.return_commit_id == 1u);
        assert(journey.active.world.object_count == 0u);
        assert(journey.origin.world.object_count == 1u);
        slot = wc_world_resolve(&journey.origin.world, journey.return_actor_key);
        assert(slot >= 0);
        assert(journey.origin.world.actor_health[slot] == 91u);
        assert(journey.traveler_key == 9001u);
    }

    {
        pt_streamed_traversal_v0 outbound = completed_traversal(4u, 91u, 0xbbu);
        prj_return_journey_v0 journey;
        prj_return_journey_v0 before;
        assert(prj_init_from_completed_traversal(&journey, &outbound) == PRJ_STATUS_OK);
        assert(prj_evict_origin(&journey).status == PRJ_STATUS_OK);
        journey.origin_snapshot[9] ^= 0x40u;
        before = journey;
        assert(prj_restore_origin(&journey).status == PRJ_STATUS_SNAPSHOT_FAILURE);
        assert(memcmp(&journey, &before, sizeof(journey)) == 0);
        assert(journey.origin_resident == 0u);
    }

    {
        pt_streamed_traversal_v0 outbound = completed_traversal(1u, 77u, 0xccu);
        prj_return_journey_v0 journey;
        prj_return_journey_v0 before;
        prj_receipt_v0 failed;
        prj_receipt_v0 retried;
        uint32_t sequence;
        uint64_t origin_phase;
        uint64_t origin_world;
        uint64_t active_phase;
        uint64_t active_world;

        assert(prj_init_from_completed_traversal(&journey, &outbound) == PRJ_STATUS_OK);
        assert(prj_evict_origin(&journey).status == PRJ_STATUS_OK);
        for (sequence = 3u; sequence <= 154u; ++sequence)
            assert(prj_advance_active(&journey, sequence, sequence, 0u).status ==
                   PRJ_STATUS_OK);
        assert(journey.active.world.accepted_transition_id == 154u);
        assert(prj_restore_origin(&journey).status == PRJ_STATUS_OK);
        before = journey;
        failed = prj_return_to_origin(&journey, 88u, 155u, 3u);
        assert(failed.status == PRJ_STATUS_PROVISION_REQUIRED);
        assert(failed.required_pair_limbs == 2u);
        assert(failed.fault_participant == PRJ_PARTICIPANT_ACTIVE);
        assert(memcmp(&journey, &before, sizeof(journey)) == 0);

        origin_phase = pww_phase_fingerprint(&journey.origin.phase);
        origin_world = wc_world_fingerprint(&journey.origin.world);
        active_phase = pww_phase_fingerprint(&journey.active.phase);
        active_world = wc_world_fingerprint(&journey.active.world);
        assert(prj_provision_active_pair_limbs(&journey, 2u) == PRJ_STATUS_OK);
        assert(pww_phase_fingerprint(&journey.origin.phase) == origin_phase);
        assert(wc_world_fingerprint(&journey.origin.world) == origin_world);
        assert(pww_phase_fingerprint(&journey.active.phase) == active_phase);
        assert(wc_world_fingerprint(&journey.active.world) == active_world);
        retried = prj_return_to_origin(&journey, 88u, 155u, 3u);
        assert(retried.status == PRJ_STATUS_OK);
        assert(retried.return_commit_id == 1u);
    }

    {
        pt_streamed_traversal_v0 outbound = completed_traversal(4u, 91u, 0xddu);
        prj_return_journey_v0 journey;
        prj_return_journey_v0 before;
        prj_receipt_v0 duplicate;
        assert(prj_init_from_completed_traversal(&journey, &outbound) == PRJ_STATUS_OK);
        assert(prj_evict_origin(&journey).status == PRJ_STATUS_OK);
        assert(prj_restore_origin(&journey).status == PRJ_STATUS_OK);
        assert(prj_return_to_origin(&journey, 99u, 3u, 3u).status == PRJ_STATUS_OK);
        before = journey;
        duplicate = prj_return_to_origin(&journey, 99u, 3u, 3u);
        assert(duplicate.status == PRJ_STATUS_DUPLICATE_IGNORED);
        assert(memcmp(&journey, &before, sizeof(journey)) == 0);
    }

    {
        pt_streamed_traversal_v0 left_outbound = completed_traversal(4u, 91u, 0xeeu);
        pt_streamed_traversal_v0 right_outbound = completed_traversal(4u, 91u, 0xeeu);
        prj_return_journey_v0 left;
        prj_return_journey_v0 right;
        assert(prj_init_from_completed_traversal(&left, &left_outbound) == PRJ_STATUS_OK);
        assert(prj_init_from_completed_traversal(&right, &right_outbound) == PRJ_STATUS_OK);
        assert(prj_evict_origin(&left).status == PRJ_STATUS_OK);
        assert(prj_evict_origin(&right).status == PRJ_STATUS_OK);
        assert(prj_advance_active(&left, 3u, 1u, 2u).status == PRJ_STATUS_OK);
        assert(prj_advance_active(&right, 3u, 1u, 2u).status == PRJ_STATUS_OK);
        assert(prj_restore_origin(&left).status == PRJ_STATUS_OK);
        assert(prj_restore_origin(&right).status == PRJ_STATUS_OK);
        assert(prj_return_to_origin(&left, 111u, 4u, 3u).status == PRJ_STATUS_OK);
        assert(prj_return_to_origin(&right, 111u, 4u, 3u).status == PRJ_STATUS_OK);
        assert(memcmp(&left, &right, sizeof(left)) == 0);
        assert(prj_fingerprint(&left) == prj_fingerprint(&right));
    }

    printf("CP17 empty origin snapshot and eviction leave active simulation unchanged: PASS\n");
    printf("CP17 active zone continues while origin is nonresident: PASS\n");
    printf("CP17 restore reproduces exact origin Phase/world state: PASS\n");
    printf("CP17 corrupt snapshot rejection is atomic: PASS\n");
    printf("CP17 explicit return handoff preserves health and stable traveler identity: PASS\n");
    printf("CP17 provisioning fault rolls back both cells and retries the same return cause: PASS\n");
    printf("CP17 duplicate return is idempotent and deterministic replay matches: PASS\n");
    printf("PASS CP17 evictable origin and deterministic return journey\n");
    return 0;
}
