#define _POSIX_C_SOURCE 200809L
#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define AXIS_CAPACITY 64
#define ITERATIONS UINT64_C(200000)

static double seconds_between(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
}

int main(void) {
    qbl_orthad_axis_u128 source_axes[AXIS_CAPACITY];
    memset(source_axes, 0, sizeof(source_axes));
    source_axes[0].origin_product_lo = 1;
    source_axes[0].current_product_lo = 1;
    source_axes[0].flags = QBL_ORTHAD_AXIS_ACTIVE;
    qbl_orthad_local_state_u64 source = {
        1, 1, 0, 0, 0, source_axes, AXIS_CAPACITY, 1,
    };
    for (uint64_t i = 0; i < 45; ++i) {
        qbl_transition_u64 receipt;
        memset(&receipt, 0, sizeof(receipt));
        if (qbl_step_orthad_local_u64(&source, &receipt) != QBL_STATUS_OK) {
            return 1;
        }
    }

    uint8_t snapshot[4096];
    uint64_t written = 0;
    if (qbl_snapshot_write_u64(&source, snapshot, sizeof(snapshot), &written) !=
        QBL_STATUS_OK) {
        return 1;
    }

    volatile uint64_t sink = 0;
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (uint64_t i = 0; i < ITERATIONS; ++i) {
        uint64_t size = 0;
        if (qbl_snapshot_write_u64(&source, snapshot, sizeof(snapshot), &size) !=
            QBL_STATUS_OK) {
            return 1;
        }
        sink ^= snapshot[QBL_SNAPSHOT_CHECKSUM_OFFSET] ^ size;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    const double encode_seconds = seconds_between(start, end);

    qbl_orthad_axis_u128 target_axes[AXIS_CAPACITY];
    qbl_orthad_local_state_u64 target = {
        1, 1, 0, 0, 0, target_axes, AXIS_CAPACITY, 1,
    };
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (uint64_t i = 0; i < ITERATIONS; ++i) {
        memset(target_axes, 0, sizeof(target_axes));
        target.u = 1;
        target.v = 1;
        target.domain = 0;
        target.local_position = 0;
        target.quarter_turns = 0;
        target.axis_count = 1;
        if (qbl_snapshot_read_u64(snapshot, written, &target) != QBL_STATUS_OK) {
            return 1;
        }
        sink ^= target.u ^ target.axis_count;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    const double decode_seconds = seconds_between(start, end);

    printf("{\n");
    printf("  \"iterations\": %" PRIu64 ",\n", ITERATIONS);
    printf("  \"snapshot_bytes\": %" PRIu64 ",\n", written);
    printf("  \"encode_ns\": %.3f,\n",
           encode_seconds * 1e9 / (double)ITERATIONS);
    printf("  \"decode_ns\": %.3f,\n",
           decode_seconds * 1e9 / (double)ITERATIONS);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
