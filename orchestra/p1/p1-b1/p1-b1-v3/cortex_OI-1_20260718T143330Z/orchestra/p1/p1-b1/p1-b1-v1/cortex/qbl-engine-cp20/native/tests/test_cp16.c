#include "phase_zone_traversal_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void init_traversal(pt_streamed_traversal_v0 *traversal,
                           uint32_t destination_limit) {
    assert(pt_traversal_init(traversal, 7u, 9001u, 1000u, 1001u,
                             200u, 4u, 0u, 4u, destination_limit) == PT_STATUS_OK);
}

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

int main(void) {
    {
        pt_streamed_traversal_v0 traversal;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admission;
        pt_traversal_receipt_v0 receipt;
        uint64_t source_before_completion;
        uint64_t destination_before_completion;
        int destination_slot;
        init_traversal(&traversal, 4u);
        assert(pt_bootstrap_source(&traversal, 1u, 91u).status == PT_STATUS_OK);
        assert(pt_request_destination(&traversal, 1u).status == PT_STATUS_OK);
        source_before_completion = traversal.source.world.accepted_transition_id;
        destination_before_completion = traversal.destination.world.accepted_transition_id;
        input = ready_completion(&traversal, 0xaau);
        admission = pt_admit_completion(&traversal, &input);
        assert(admission.status == PC_STATUS_ACCEPTED);
        assert(traversal.source.world.accepted_transition_id == source_before_completion);
        assert(traversal.destination.world.accepted_transition_id == destination_before_completion);
        assert(pt_advance_source(&traversal, 2u, 1u, 0u).status == PT_STATUS_OK);
        assert(pt_advance_source(&traversal, 3u, 2u, 0u).status == PT_STATUS_OK);
        receipt = pt_traverse(&traversal, admission.record.admission_id, 4u, 2u);
        assert(receipt.status == PT_STATUS_OK);
        assert(receipt.source_primitive == 1u);
        assert(receipt.destination_primitive == 2u);
        assert(receipt.traversal_commit_id == 1u);
        assert(traversal.source.world.object_count == 0u);
        assert(traversal.destination.world.object_count == 1u);
        destination_slot = wc_world_resolve(&traversal.destination.world,
                                            traversal.destination_actor_key);
        assert(destination_slot >= 0);
        assert(traversal.destination.world.actor_health[destination_slot] == 91u);
        assert(traversal.traveler_key == 9001u);
    }

    {
        pt_streamed_traversal_v0 traversal;
        pt_streamed_traversal_v0 before_traverse;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admission;
        init_traversal(&traversal, 4u);
        assert(pt_bootstrap_source(&traversal, 1u, 91u).status == PT_STATUS_OK);
        assert(pt_request_destination(&traversal, 1u).status == PT_STATUS_OK);
        input = ready_completion(&traversal, 0xbbu);
        admission = pt_admit_completion(&traversal, &input);
        assert(admission.status == PC_STATUS_ACCEPTED);
        assert(pt_advance_destination(&traversal, 2u, 0u, 0u).status == PT_STATUS_OK);
        before_traverse = traversal;
        assert(pt_traverse(&traversal, admission.record.admission_id, 2u, 3u).status ==
               PT_STATUS_COMPLETION_STALE);
        assert(memcmp(&traversal, &before_traverse, sizeof(traversal)) == 0);
    }

    {
        pt_streamed_traversal_v0 traversal;
        pt_streamed_traversal_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admission;
        pt_traversal_receipt_v0 failed;
        pt_traversal_receipt_v0 retried;
        uint32_t sequence;
        uint64_t source_phase;
        uint64_t source_world;
        uint64_t destination_phase;
        uint64_t destination_world;
        init_traversal(&traversal, 1u);
        assert(pt_bootstrap_source(&traversal, 1u, 77u).status == PT_STATUS_OK);
        for (sequence = 1u; sequence <= 153u; ++sequence)
            assert(pt_advance_destination(&traversal, sequence, sequence, 0u).status == PT_STATUS_OK);
        assert(pt_request_destination(&traversal, 154u).status == PT_STATUS_OK);
        assert(traversal.destination.world.accepted_transition_id == 154u);
        input = ready_completion(&traversal, 0xccu);
        admission = pt_admit_completion(&traversal, &input);
        before = traversal;
        failed = pt_traverse(&traversal, admission.record.admission_id, 2u, 155u);
        assert(failed.status == PT_STATUS_PROVISION_REQUIRED);
        assert(failed.required_pair_limbs == 2u);
        assert(memcmp(&traversal, &before, sizeof(traversal)) == 0);
        source_phase = pww_phase_fingerprint(&traversal.source.phase);
        source_world = wc_world_fingerprint(&traversal.source.world);
        destination_phase = pww_phase_fingerprint(&traversal.destination.phase);
        destination_world = wc_world_fingerprint(&traversal.destination.world);
        assert(pt_provision_destination_pair_limbs(&traversal, 2u) == PT_STATUS_OK);
        assert(pww_phase_fingerprint(&traversal.source.phase) == source_phase);
        assert(wc_world_fingerprint(&traversal.source.world) == source_world);
        assert(pww_phase_fingerprint(&traversal.destination.phase) == destination_phase);
        assert(wc_world_fingerprint(&traversal.destination.world) == destination_world);
        retried = pt_traverse(&traversal, admission.record.admission_id, 2u, 155u);
        assert(retried.status == PT_STATUS_OK);
        assert(retried.traversal_commit_id == 1u);
    }

    {
        pt_streamed_traversal_v0 traversal;
        pt_streamed_traversal_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admission;
        pt_traversal_receipt_v0 duplicate;
        init_traversal(&traversal, 4u);
        assert(pt_bootstrap_source(&traversal, 1u, 91u).status == PT_STATUS_OK);
        assert(pt_request_destination(&traversal, 1u).status == PT_STATUS_OK);
        input = ready_completion(&traversal, 0xddu);
        admission = pt_admit_completion(&traversal, &input);
        assert(pt_traverse(&traversal, admission.record.admission_id, 2u, 2u).status == PT_STATUS_OK);
        before = traversal;
        duplicate = pt_traverse(&traversal, admission.record.admission_id, 2u, 2u);
        assert(duplicate.status == PT_STATUS_DUPLICATE_IGNORED);
        assert(memcmp(&traversal, &before, sizeof(traversal)) == 0);
    }

    {
        pt_streamed_traversal_v0 left;
        pt_streamed_traversal_v0 right;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 left_admission;
        pc_admission_receipt_v0 right_admission;
        init_traversal(&left, 4u);
        init_traversal(&right, 4u);
        assert(pt_bootstrap_source(&left, 1u, 91u).status == PT_STATUS_OK);
        assert(pt_bootstrap_source(&right, 1u, 91u).status == PT_STATUS_OK);
        assert(pt_request_destination(&left, 1u).status == PT_STATUS_OK);
        assert(pt_request_destination(&right, 1u).status == PT_STATUS_OK);
        input = ready_completion(&left, 0xeeu);
        left_admission = pt_admit_completion(&left, &input);
        right_admission = pt_admit_completion(&right, &input);
        assert(pt_traverse(&left, left_admission.record.admission_id, 2u, 2u).status == PT_STATUS_OK);
        assert(pt_traverse(&right, right_admission.record.admission_id, 2u, 2u).status == PT_STATUS_OK);
        assert(memcmp(&left, &right, sizeof(left)) == 0);
        assert(pt_traversal_fingerprint(&left) == pt_traversal_fingerprint(&right));
    }

    printf("CP16 completion admission leaves both simulation cells unchanged: PASS\n");
    printf("CP16 source remains locally active while destination streaming is pending: PASS\n");
    printf("CP16 atomic actor handoff preserves health and stable traveler identity: PASS\n");
    printf("CP16 stale destination completion rejects before either handoff mutation: PASS\n");
    printf("CP16 provisioning fault rolls back both cells and retries the same completion: PASS\n");
    printf("CP16 duplicate handoff is exactly-once and deterministic replay matches: PASS\n");
    printf("PASS CP16 two-zone streamed traversal transaction\n");
    return 0;
}
