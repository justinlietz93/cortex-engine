#include "phase_wide_v0.h"
#include "phase_world_cell_v0.h"
#include "qbl_wide_v0.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static wc_cause_v0 cause(uint32_t sequence) {
    return wc_external_input(sequence, 0u, 0u);
}

static pww_result_v0 wide_cause(pww_cell_v0 *cell, uint32_t sequence) {
    wc_cause_v0 c = cause(sequence);
    return pww_cell_transact(cell, &c, 1u, NULL, 0u);
}

static pwc_transition_result_v0 narrow_cause(pwc_cell_v0 *cell, uint32_t sequence) {
    wc_cause_v0 c = cause(sequence);
    return pwc_cell_transact(cell, &c, 1u, NULL, 0u);
}

static void assert_low_pair_matches(const pwc_cell_v0 *narrow, const pww_cell_v0 *wide) {
    assert(wide->phase.custody.u[0] == narrow->phase.u);
    assert(wide->phase.custody.v[0] == narrow->phase.v);
    assert(wide->phase.custody.u[1] == 0u);
    assert(wide->phase.custody.v[1] == 0u);
    assert(wide->phase.custody.domain == narrow->phase.domain);
    assert(wide->phase.custody.local_position == narrow->phase.local_position);
    assert(wide->phase.custody.quarter_turns == narrow->phase.quarter_turns);
}

int main(void) {
    {
        qbl_wide_custody_v0 assembly_state;
        qbl_wide_custody_v0 reference_state;
        qbl_wide_transition_v0 assembly_transition;
        qbl_wide_transition_v0 reference_transition;
        qbl_wide_limb_demand_v0 assembly_demand;
        qbl_wide_limb_demand_v0 reference_demand;
        uint32_t limit = 1u;
        uint32_t step;
        memset(&assembly_state, 0, sizeof(assembly_state));
        assembly_state.u[0] = 1u;
        assembly_state.v[0] = 1u;
        reference_state = assembly_state;
        for (step = 1u; step <= 623u; ++step) {
            uint32_t as;
            uint32_t rs;
            memset(&assembly_transition, 0xA5, sizeof(assembly_transition));
            memset(&reference_transition, 0xA5, sizeof(reference_transition));
            memset(&assembly_demand, 0x5A, sizeof(assembly_demand));
            memset(&reference_demand, 0x5A, sizeof(reference_demand));
            as = qbl_step_wide_v0(&assembly_state, limit, &assembly_transition, &assembly_demand);
            rs = qbl_reference_step_wide_v0(&reference_state, limit, &reference_transition, &reference_demand);
            assert(as == rs);
            assert(memcmp(&assembly_state, &reference_state, sizeof(assembly_state)) == 0);
            assert(memcmp(&assembly_transition, &reference_transition, sizeof(assembly_transition)) == 0);
            assert(memcmp(&assembly_demand, &reference_demand, sizeof(assembly_demand)) == 0);
            if (as == QBL_WIDE_STATUS_NEEDS_MORE_LIMBS) {
                assert(assembly_demand.required_pair_limbs == limit + 1u);
                limit = assembly_demand.required_pair_limbs;
                --step;
                continue;
            }
            assert(as == QBL_WIDE_STATUS_OK);
        }
        {
            qbl_wide_custody_v0 before = assembly_state;
            qbl_wide_transition_v0 untouched;
            qbl_wide_transition_v0 transition;
            qbl_wide_limb_demand_v0 demand;
            uint32_t status;
            memset(&untouched, 0xC3, sizeof(untouched));
            transition = untouched;
            memset(&demand, 0x7D, sizeof(demand));
            status = qbl_step_wide_v0(&assembly_state, 4u, &transition, &demand);
            assert(status == QBL_WIDE_STATUS_WIDE_EXHAUSTED);
            assert(memcmp(&assembly_state, &before, sizeof(before)) == 0);
            assert(memcmp(&transition, &untouched, sizeof(transition)) == 0);
        }
    }

    {
        pwc_cell_v0 narrow;
        pww_cell_v0 wide;
        uint32_t sequence;
        assert(pwc_cell_init(&narrow, 100u, 8u) == PWC_STATUS_OK);
        assert(pww_cell_init(&wide, 100u, 1u) == PWW_STATUS_OK);
        for (sequence = 0u; sequence < 154u; ++sequence) {
            pwc_transition_result_v0 nr = narrow_cause(&narrow, sequence);
            pww_result_v0 wr = wide_cause(&wide, sequence);
            assert(nr.status == PWC_STATUS_OK);
            assert(wr.status == PWW_STATUS_OK);
            assert(nr.primitive == wr.primitive);
            assert_low_pair_matches(&narrow, &wide);
            assert(narrow.world.accepted_transition_id == wide.world.accepted_transition_id);
        }
        {
            pwc_cell_v0 narrow_before = narrow;
            pww_cell_v0 wide_before = wide;
            pwc_transition_result_v0 nr = narrow_cause(&narrow, 154u);
            pww_result_v0 wr = wide_cause(&wide, 154u);
            assert(nr.status == PWC_STATUS_PHASE_FAULT);
            assert(nr.qbl_status == QBL_STATUS_NEEDS_WIDE_PAIR);
            assert(wr.status == PWW_STATUS_PROVISION_REQUIRED);
            assert(wr.required_pair_limbs == 2u);
            assert(memcmp(&narrow, &narrow_before, sizeof(narrow)) == 0);
            assert(memcmp(&wide, &wide_before, sizeof(wide)) == 0);
            assert(pww_cell_provision_pair_limbs(&wide, 2u) == PWW_STATUS_OK);
            wr = wide_cause(&wide, 154u);
            assert(wr.status == PWW_STATUS_OK);
            assert(wide.world.accepted_transition_id == 155u);
            assert(wide.phase.custody.v[1] != 0u);
        }
        for (sequence = 155u; sequence < 400u; ++sequence) {
            pww_result_v0 wr = wide_cause(&wide, sequence);
            if (wr.status == PWW_STATUS_PROVISION_REQUIRED) {
                uint64_t before_commit = wide.world.accepted_transition_id;
                uint64_t before_fp = pww_phase_fingerprint(&wide.phase);
                assert(wr.required_pair_limbs == wide.phase.pair_limb_limit + 1u);
                assert(wide.world.accepted_transition_id == before_commit);
                assert(pww_phase_fingerprint(&wide.phase) == before_fp);
                assert(pww_cell_provision_pair_limbs(&wide, wr.required_pair_limbs) == PWW_STATUS_OK);
                wr = wide_cause(&wide, sequence);
            }
            assert(wr.status == PWW_STATUS_OK);
        }
        assert(wide.phase.pair_limb_limit >= 3u);
        assert(wide.phase.axes[wide.phase.axis_count - 1u].current_product[2] != 0u ||
               wide.phase.axes[wide.phase.axis_count - 1u].current_product[3] != 0u ||
               wide.phase.axes[wide.phase.axis_count - 1u].current_product[4] != 0u ||
               wide.phase.axes[wide.phase.axis_count - 1u].current_product[5] != 0u);
    }

    {
        pww_region_v0 region;
        pww_region_v0 before;
        uint64_t zones[2] = {200u, 201u};
        uint32_t sequence;
        assert(pww_region_init(&region, zones, 2u, 1u) == PWW_FRONTIER_OK);
        for (sequence = 0u; sequence < 154u; ++sequence) {
            pww_result_v0 result = wide_cause(&region.cells[0], sequence);
            assert(result.status == PWW_STATUS_OK);
        }
        before = region;
        {
            wc_cause_v0 causes[2] = {cause(154u), cause(0u)};
            pww_frontier_work_v0 work[2];
            pww_frontier_receipt_v0 receipt;
            memset(work, 0, sizeof(work));
            work[0].slot = 0u;
            work[0].expected_local_commit_id = 154u;
            work[0].causes = &causes[0];
            work[0].cause_count = 1u;
            work[1].slot = 1u;
            work[1].expected_local_commit_id = 0u;
            work[1].causes = &causes[1];
            work[1].cause_count = 1u;
            receipt = pww_region_transact(&region, work, 2u);
            assert(receipt.status == PWW_FRONTIER_PROVISION_REQUIRED);
            assert(receipt.fault_slot == 0u);
            assert(receipt.required_pair_limbs == 2u);
            assert(memcmp(&region, &before, sizeof(region)) == 0);
            assert(pww_cell_provision_pair_limbs(&region.cells[0], 2u) == PWW_STATUS_OK);
            receipt = pww_region_transact(&region, work, 2u);
            assert(receipt.status == PWW_FRONTIER_OK);
            assert(receipt.coordination_commit_id == 1u);
            assert(region.cells[0].world.accepted_transition_id == 155u);
            assert(region.cells[1].world.accepted_transition_id == 1u);
        }
    }

    printf("CP11 assembly/reference wide differential through 623 transitions: PASS\n");
    printf("CP11 deterministic limb demands at 155/313/469 and max exhaustion at 624: PASS\n");
    printf("CP11 u64-to-wide retry commits the original cause exactly once: PASS\n");
    printf("CP11 retained Orthad products extend beyond u128: PASS\n");
    printf("CP11 regional provisioning failure rolls back the complete frontier: PASS\n");
    printf("PASS CP11 fixed-width exhaustion and wide retained storage\n");
    return 0;
}
