#include "phase_cell_snapshot_v1.h"

#include <assert.h>
#include <stdio.h>

#define ZONE_ZERO UINT64_C(4611688217451692032)

int main(int argc, char **argv) {
    pww_cell_v0 cell;
    uint8_t bytes[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 receipt;
    uint32_t sequence;
    FILE *file;
    if (argc != 2) return 2;
    assert(pww_cell_init(&cell, ZONE_ZERO, QBL_WIDE_MAX_PAIR_LIMBS) == PWW_STATUS_OK);
    for (sequence = 0u; sequence < 500u; ++sequence) {
        wc_cause_v0 cause = wc_external_input(sequence, 0u, 0u);
        wc_intent_v0 intent;
        const wc_intent_v0 *intents = NULL;
        size_t count = 0u;
        pww_result_v0 result;
        if (sequence == 0u) { intent = wc_spawn_actor(sequence, 100u, 0u); intents = &intent; count = 1u; }
        else if (sequence == 1u) { intent = wc_replace_kinematics(sequence, 1u, 65536, 131072, 196608, 1, -2, 3); intents = &intent; count = 1u; }
        else if (sequence == 2u) { intent = wc_apply_health_delta(sequence, 1u, -7); intents = &intent; count = 1u; }
        result = pww_cell_transact(&cell, &cause, 1u, intents, count);
        assert(result.status == PWW_STATUS_OK);
    }
    assert(pcs_snapshot_encode_v1(&cell, bytes, sizeof(bytes), &receipt) == PCS_STATUS_OK);
    file = fopen(argv[1], "wb");
    if (file == NULL) return 3;
    if (fwrite(bytes, 1u, receipt.snapshot_bytes, file) != receipt.snapshot_bytes) return 4;
    if (fclose(file) != 0) return 5;
    printf("snapshot_bytes=%llu\n", (unsigned long long)receipt.snapshot_bytes);
    printf("local_commit_id=%llu\n", (unsigned long long)receipt.source_local_commit_id);
    return 0;
}
