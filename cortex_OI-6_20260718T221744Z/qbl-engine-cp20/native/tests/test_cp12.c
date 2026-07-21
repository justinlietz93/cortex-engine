#include "phase_cell_snapshot_v1.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#define ZONE_ZERO UINT64_C(4611688217451692032)

static void build_cell(pww_cell_v0 *cell, uint32_t transitions) {
    uint32_t sequence;
    assert(pww_cell_init(cell, ZONE_ZERO, QBL_WIDE_MAX_PAIR_LIMBS) == PWW_STATUS_OK);
    for (sequence = 0u; sequence < transitions; ++sequence) {
        wc_cause_v0 cause = wc_external_input(sequence, 0u, 0u);
        wc_intent_v0 intent;
        const wc_intent_v0 *intents = NULL;
        size_t intent_count = 0u;
        pww_result_v0 result;
        if (sequence == 0u) {
            intent = wc_spawn_actor(sequence, 100u, 0u);
            intents = &intent;
            intent_count = 1u;
        } else if (sequence == 1u) {
            intent = wc_replace_kinematics(sequence, 1u, 65536, 131072, 196608, 1, -2, 3);
            intents = &intent;
            intent_count = 1u;
        } else if (sequence == 2u) {
            intent = wc_apply_health_delta(sequence, 1u, -7);
            intents = &intent;
            intent_count = 1u;
        }
        result = pww_cell_transact(cell, &cause, 1u, intents, intent_count);
        assert(result.status == PWW_STATUS_OK);
        assert(result.local_commit_id == (uint64_t)sequence + 1u);
    }
}

static void continue_cell(pww_cell_v0 *cell, uint32_t start, uint32_t count) {
    uint32_t sequence;
    for (sequence = start; sequence < start + count; ++sequence) {
        wc_cause_v0 cause = wc_external_input(sequence, 0u, 0u);
        pww_result_v0 result = pww_cell_transact(cell, &cause, 1u, NULL, 0u);
        assert(result.status == PWW_STATUS_OK);
    }
}

static void put_u64_local(uint8_t *bytes, size_t offset, uint64_t value) {
    size_t i;
    for (i = 0u; i < 8u; ++i) bytes[offset + i] = (uint8_t)(value >> (8u * i));
}

int main(void) {
    pww_cell_v0 source, loaded, uninterrupted, sentinel;
    pcs_receipt_v1 encoded, decoded;
    uint8_t bytes[PCS_V1_MAX_SIZE];
    size_t size;
    size_t index;

    build_cell(&source, 500u);
    memset(bytes, 0xa5, sizeof(bytes));
    assert(pcs_snapshot_encode_v1(&source, bytes, sizeof(bytes), &encoded) == PCS_STATUS_OK);
    size = encoded.snapshot_bytes;
    assert(size == pcs_snapshot_size_v1(&source));
    assert(encoded.source_local_commit_id == 500u);
    assert(encoded.source_zone_key == ZONE_ZERO);
    memset(&loaded, 0xcc, sizeof(loaded));
    assert(pcs_snapshot_decode_v1(bytes, size, &loaded, &decoded) == PCS_STATUS_OK);
    assert(memcmp(&source, &loaded, sizeof(source)) == 0);
    assert(memcmp(&encoded, &decoded, sizeof(encoded)) == 0);
    puts("CP12 combined wide Phase/world snapshot roundtrip: PASS");

    uninterrupted = source;
    continue_cell(&uninterrupted, 500u, 20u);
    continue_cell(&loaded, 500u, 20u);
    assert(memcmp(&uninterrupted, &loaded, sizeof(loaded)) == 0);
    puts("CP12 destroy/load/continue equivalence through 520 commits: PASS");

    sentinel = source;
    for (index = 0u; index < size; ++index) {
        uint8_t corrupted[PCS_V1_MAX_SIZE];
        pww_cell_v0 destination = sentinel;
        memcpy(corrupted, bytes, size);
        corrupted[index] ^= 1u;
        assert(pcs_snapshot_decode_v1(corrupted, size, &destination, &decoded) != PCS_STATUS_OK);
        assert(memcmp(&destination, &sentinel, sizeof(destination)) == 0);
    }
    for (index = 0u; index < size; ++index) {
        pww_cell_v0 destination = sentinel;
        assert(pcs_snapshot_decode_v1(bytes, index, &destination, &decoded) != PCS_STATUS_OK);
        assert(memcmp(&destination, &sentinel, sizeof(destination)) == 0);
    }
    puts("CP12 corruption/truncation rejection and decode atomicity: PASS");

    {
        uint8_t semantic[PCS_V1_MAX_SIZE];
        uint64_t world_offset;
        pww_cell_v0 destination = sentinel;
        memcpy(semantic, bytes, size);
        world_offset = (uint64_t)PCS_V1_HEADER_SIZE
            + (uint64_t)source.phase.axis_count * PCS_V1_AXIS_RECORD_SIZE;
        semantic[world_offset + 40u] ^= 1u;
        put_u64_local(semantic, PCS_CHECKSUM_OFFSET, 0u);
        put_u64_local(semantic, PCS_CHECKSUM_OFFSET, pcs_crc64_ecma(semantic, size));
        assert(pcs_snapshot_decode_v1(semantic, size, &destination, &decoded) == PCS_STATUS_INVALID_SNAPSHOT);
        assert(memcmp(&destination, &sentinel, sizeof(destination)) == 0);
    }
    puts("CP12 valid-checksum semantic corruption rejection: PASS");

    {
        pww_cell_v0 first, middle, last, restored;
        pcs_receipt_v1 middle_receipt;
        uint8_t middle_bytes[PCS_V1_MAX_SIZE];
        build_cell(&first, 10u);
        build_cell(&middle, 30u);
        build_cell(&last, 50u);
        assert(pcs_snapshot_encode_v1(&middle, middle_bytes, sizeof(middle_bytes), &middle_receipt) == PCS_STATUS_OK);
        continue_cell(&first, 10u, 7u);
        continue_cell(&last, 50u, 11u);
        assert(pcs_snapshot_decode_v1(middle_bytes, middle_receipt.snapshot_bytes, &restored, &decoded) == PCS_STATUS_OK);
        assert(memcmp(&restored, &middle, sizeof(middle)) == 0);
        assert(first.world.accepted_transition_id == 17u);
        assert(last.world.accepted_transition_id == 61u);
        assert(restored.world.accepted_transition_id == 30u);
    }
    puts("CP12 independent cell streaming without regional save barrier: PASS");

    assert(bytes[48] == PCS_V1_FLAG_WORDLESS);
    puts("CP12 wordless local receipt with no global tick/coordinator state: PASS");
    puts("PASS CP12 combined local-cell persistence");
    return 0;
}
