#include "phase_streamed_slice_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static pc_completion_input_v0 ready_completion(
    const ps_streamed_zone_slice_v0 *slice,
    uint64_t content_hash) {
    pc_completion_input_v0 input;
    memset(&input, 0, sizeof(input));
    input.effect_id = slice->stream_effect_id;
    input.asset_key = slice->asset_key;
    input.content_version = slice->content_version;
    input.variant = slice->variant;
    input.result = PC_RESULT_READY;
    input.content_hash = content_hash;
    input.byte_length = 4096u;
    return input;
}

static void init_slice(ps_streamed_zone_slice_v0 *slice) {
    assert(ps_slice_init(slice, 7u, 1000u, 100u, 3u, 0u, 4u) == PS_STATUS_OK);
}

int main(void) {
    {
        ps_streamed_zone_slice_v0 slice;
        ps_slice_receipt_v0 bootstrap;
        ps_slice_receipt_v0 activation;
        pc_admission_receipt_v0 admitted;
        pc_completion_input_v0 input;
        uint64_t commit_before_completion;

        init_slice(&slice);
        bootstrap = ps_slice_bootstrap_actor(&slice, 1u, 100u);
        assert(bootstrap.status == PS_STATUS_OK);
        assert(bootstrap.primitive == QBL_WIDE_PRIMITIVE_B);
        assert(bootstrap.local_commit_id == 1u);
        assert(slice.actor_spawned == 1u);
        assert(slice.request_dispatched == 1u);
        assert(slice.stream_effect_id != 0u);
        assert(slice.cell.world.object_count == 1u);
        assert(slice.cell.world.pos_x[0] == 0);

        commit_before_completion = slice.cell.world.accepted_transition_id;
        input = ready_completion(&slice, 0xaau);
        admitted = ps_slice_admit_completion(&slice, &input);
        assert(admitted.status == PC_STATUS_ACCEPTED);
        assert(slice.cell.world.accepted_transition_id == commit_before_completion);
        assert(slice.zone_active == 0u);

        activation = ps_slice_activate_zone(
            &slice, admitted.record.admission_id, 2u, 65536, 0, 0);
        assert(activation.status == PS_STATUS_OK);
        assert(activation.primitive == QBL_WIDE_PRIMITIVE_Q);
        assert(activation.local_commit_id == 2u);
        assert(slice.zone_active == 1u);
        assert(slice.cell.world.pos_x[0] == 65536);
        assert(slice.consumed_admission_id == admitted.record.admission_id);
    }

    {
        ps_streamed_zone_slice_v0 slice;
        ps_streamed_zone_slice_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admitted;
        init_slice(&slice);
        assert(ps_slice_bootstrap_actor(&slice, 1u, 100u).status == PS_STATUS_OK);
        before = slice;
        input = ready_completion(&slice, 0xbbu);
        admitted = ps_slice_admit_completion(&slice, &input);
        assert(admitted.status == PC_STATUS_ACCEPTED);
        assert(memcmp(&slice.cell, &before.cell, sizeof(slice.cell)) == 0);
        assert(slice.zone_active == 0u);
    }

    {
        ps_streamed_zone_slice_v0 slice;
        ps_streamed_zone_slice_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admitted;
        init_slice(&slice);
        assert(ps_slice_bootstrap_actor(&slice, 1u, 100u).status == PS_STATUS_OK);
        input = ready_completion(&slice, 0xccu);
        admitted = ps_slice_admit_completion(&slice, &input);
        assert(admitted.status == PC_STATUS_ACCEPTED);
        assert(ps_slice_advance_local_cause(&slice, 2u, 0u, 0u).status == PS_STATUS_OK);
        before = slice;
        assert(ps_slice_activate_zone(
                   &slice, admitted.record.admission_id, 3u, 65536, 0, 0)
                   .status == PS_STATUS_COMPLETION_STALE);
        assert(memcmp(&slice, &before, sizeof(slice)) == 0);
    }

    {
        ps_streamed_zone_slice_v0 slice;
        ps_streamed_zone_slice_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admitted;
        ps_slice_receipt_v0 failed;
        ps_slice_receipt_v0 retried;
        init_slice(&slice);
        assert(ps_slice_bootstrap_actor(&slice, 1u, 100u).status == PS_STATUS_OK);
        input = ready_completion(&slice, 0xddu);
        admitted = ps_slice_admit_completion(&slice, &input);
        assert(admitted.status == PC_STATUS_ACCEPTED);
        before = slice;
        failed = ps_slice_activate_zone(
            &slice, admitted.record.admission_id, 2u,
            WC_CP7_OBJECT_CAPACITY << 20, 0, 0);
        assert(failed.status == PS_STATUS_WORLD_FAILURE);
        assert(memcmp(&slice, &before, sizeof(slice)) == 0);
        retried = ps_slice_activate_zone(
            &slice, admitted.record.admission_id, 2u, 65536, 0, 0);
        assert(retried.status == PS_STATUS_OK);
        assert(slice.zone_active == 1u);
    }

    {
        ps_streamed_zone_slice_v0 slice;
        ps_streamed_zone_slice_v0 before;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 admitted;
        ps_slice_receipt_v0 duplicate;
        init_slice(&slice);
        assert(ps_slice_bootstrap_actor(&slice, 1u, 100u).status == PS_STATUS_OK);
        input = ready_completion(&slice, 0xeeu);
        admitted = ps_slice_admit_completion(&slice, &input);
        assert(ps_slice_activate_zone(
                   &slice, admitted.record.admission_id, 2u, 65536, 0, 0)
                   .status == PS_STATUS_OK);
        before = slice;
        duplicate = ps_slice_activate_zone(
            &slice, admitted.record.admission_id, 2u, 65536, 0, 0);
        assert(duplicate.status == PS_STATUS_DUPLICATE_IGNORED);
        assert(memcmp(&slice, &before, sizeof(slice)) == 0);
    }

    {
        ps_streamed_zone_slice_v0 left;
        ps_streamed_zone_slice_v0 right;
        pc_completion_input_v0 input;
        pc_admission_receipt_v0 left_admitted;
        pc_admission_receipt_v0 right_admitted;
        init_slice(&left);
        init_slice(&right);
        assert(ps_slice_bootstrap_actor(&left, 1u, 100u).status == PS_STATUS_OK);
        assert(ps_slice_bootstrap_actor(&right, 1u, 100u).status == PS_STATUS_OK);
        input = ready_completion(&left, 0xffu);
        left_admitted = ps_slice_admit_completion(&left, &input);
        right_admitted = ps_slice_admit_completion(&right, &input);
        assert(left_admitted.status == PC_STATUS_ACCEPTED);
        assert(right_admitted.status == PC_STATUS_ACCEPTED);
        assert(ps_slice_activate_zone(
                   &left, left_admitted.record.admission_id, 2u, 65536, 0, 0)
                   .status == PS_STATUS_OK);
        assert(ps_slice_activate_zone(
                   &right, right_admitted.record.admission_id, 2u, 65536, 0, 0)
                   .status == PS_STATUS_OK);
        assert(memcmp(&left, &right, sizeof(left)) == 0);
        assert(ps_slice_fingerprint(&left) == ps_slice_fingerprint(&right));
    }

    printf("CP15 streamed-zone bootstrap emits one versioned asset request: PASS\n");
    printf("CP15 completion admission alone has no simulation authority: PASS\n");
    printf("CP15 stale completion cannot activate an advanced local cell: PASS\n");
    printf("CP15 activation world fault rolls back Phase and preserves retry: PASS\n");
    printf("CP15 duplicate activation is exactly-once and idempotent: PASS\n");
    printf("CP15 complete streamed-world slice replays deterministically: PASS\n");
    printf("PASS CP15 narrow playable streamed-world data slice\n");
    return 0;
}
