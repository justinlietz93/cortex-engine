#define _POSIX_C_SOURCE 200809L
#include "phase_cell_snapshot_v1.h"

#include <assert.h>
#include <stdio.h>
#include <time.h>

#define ITERATIONS 200000u
#define ZONE_ZERO UINT64_C(4611688217451692032)

static double seconds(struct timespec a, struct timespec b) {
    return (double)(b.tv_sec - a.tv_sec) + (double)(b.tv_nsec - a.tv_nsec) / 1000000000.0;
}

int main(void) {
    pww_cell_v0 source, decoded;
    uint8_t bytes[PCS_V1_MAX_SIZE];
    pcs_receipt_v1 receipt;
    struct timespec start, end;
    uint32_t sequence, i;
    volatile uint64_t sink = 0u;
    assert(pww_cell_init(&source, ZONE_ZERO, QBL_WIDE_MAX_PAIR_LIMBS) == PWW_STATUS_OK);
    for (sequence = 0u; sequence < 500u; ++sequence) {
        wc_cause_v0 cause = wc_external_input(sequence, 0u, 0u);
        assert(pww_cell_transact(&source, &cause, 1u, NULL, 0u).status == PWW_STATUS_OK);
    }
    assert(pcs_snapshot_encode_v1(&source, bytes, sizeof(bytes), &receipt) == PCS_STATUS_OK);
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0u; i < ITERATIONS; ++i) {
        assert(pcs_snapshot_encode_v1(&source, bytes, sizeof(bytes), &receipt) == PCS_STATUS_OK);
        sink ^= bytes[i % receipt.snapshot_bytes];
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    {
        double elapsed = seconds(start, end);
        printf("{\n  \"iterations\": %u,\n  \"snapshot_bytes\": %llu,\n  \"encode_ns\": %.3f,\n", ITERATIONS, (unsigned long long)receipt.snapshot_bytes, elapsed * 1e9 / ITERATIONS);
    }
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0u; i < ITERATIONS; ++i) {
        assert(pcs_snapshot_decode_v1(bytes, receipt.snapshot_bytes, &decoded, &receipt) == PCS_STATUS_OK);
        sink ^= decoded.world.accepted_transition_id;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    {
        double elapsed = seconds(start, end);
        printf("  \"decode_ns\": %.3f,\n  \"sink\": %llu\n}\n", elapsed * 1e9 / ITERATIONS, (unsigned long long)sink);
    }
    return 0;
}
