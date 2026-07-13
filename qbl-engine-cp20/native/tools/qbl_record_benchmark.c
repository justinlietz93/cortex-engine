#define _POSIX_C_SOURCE 200809L
#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * UINT64_C(1000000000) + (uint64_t)ts.tv_nsec;
}

static double bench_record(qbl_retained_state_u64 seed, uint64_t iterations,
                           uint64_t *sink_out) {
    qbl_transition_u64 receipt;
    uint8_t byte = 0;
    uint64_t sink = 0;
    const uint64_t start = now_ns();
    for (uint64_t i = 0; i < iterations; ++i) {
        byte = 0;
        qbl_retained_state_u64 state = seed;
        state.word_bytes = &byte;
        state.word_capacity = 1;
        state.word_length = 0;
        const uint32_t status = qbl_step_record_u64(&state, &receipt);
        if (status != QBL_STATUS_OK) {
            fprintf(stderr, "record benchmark failed: %" PRIu32 "\n", status);
            return -1.0;
        }
        sink ^= state.u + state.v + state.domain + state.local_position +
                state.quarter_turns + state.word_length + byte +
                receipt.primitive + i;
    }
    const uint64_t elapsed = now_ns() - start;
    *sink_out ^= sink;
    return (double)elapsed / (double)iterations;
}

int main(void) {
    const uint64_t iterations = UINT64_C(10000000);
    uint64_t sink = 0;
    const double b_ns = bench_record(
        (qbl_retained_state_u64){34, 55, 0, 5, 5, NULL, 0, 0},
        iterations, &sink);
    const double q_ns = bench_record(
        (qbl_retained_state_u64){1, 2, 0, 0, 0, NULL, 0, 0},
        iterations, &sink);
    const double l_ns = bench_record(
        (qbl_retained_state_u64){55, 89, 0, 5, 5, NULL, 0, 0},
        iterations, &sink);
    if (b_ns < 0.0 || q_ns < 0.0 || l_ns < 0.0) {
        return 1;
    }
    printf("{\n");
    printf("  \"iterations_per_primitive\": %" PRIu64 ",\n", iterations);
    printf("  \"b_nanoseconds_per_recorded_step\": %.6f,\n", b_ns);
    printf("  \"q_nanoseconds_per_recorded_step\": %.6f,\n", q_ns);
    printf("  \"l_nanoseconds_per_recorded_step\": %.6f,\n", l_ns);
    printf("  \"b_recorded_steps_per_second\": %.3f,\n", 1.0e9 / b_ns);
    printf("  \"q_recorded_steps_per_second\": %.3f,\n", 1.0e9 / q_ns);
    printf("  \"l_recorded_steps_per_second\": %.3f,\n", 1.0e9 / l_ns);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
