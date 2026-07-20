#define _POSIX_C_SOURCE 200809L
#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static double now_seconds(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0.0;
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static double run_primitive(uint32_t primitive, uint64_t iterations,
                            volatile uint64_t *sink) {
    qbl_orthad_axis_u128 axes[2];
    qbl_orthad_local_state_u64 state;
    qbl_transition_u64 receipt;
    const double start = now_seconds();
    for (uint64_t i = 0; i < iterations; ++i) {
        memset(axes, 0, sizeof(axes));
        memset(&state, 0, sizeof(state));
        memset(&receipt, 0, sizeof(receipt));
        state.axes = axes;
        state.axis_capacity = 2;
        state.axis_count = 1;
        axes[0].origin_product_lo = 1;
        axes[0].flags = QBL_ORTHAD_AXIS_ACTIVE;
        if (primitive == QBL_PRIMITIVE_B) {
            state.u = 1; state.v = 1;
            axes[0].current_product_lo = 1;
        } else if (primitive == QBL_PRIMITIVE_Q) {
            state.u = 1; state.v = 2;
            axes[0].current_product_lo = 2;
        } else {
            state.u = 55; state.v = 89;
            state.local_position = 5;
            state.quarter_turns = 5;
            axes[0].current_product_lo = 4895;
            axes[0].phase_quadrant = 1;
        }
        const uint32_t status = qbl_step_orthad_local_u64(&state, &receipt);
        if (status != QBL_STATUS_OK || receipt.primitive != primitive) {
            return -1.0;
        }
        *sink ^= state.u ^ state.v ^ state.axis_count ^
                 axes[state.axis_count - 1].current_product_lo;
    }
    return now_seconds() - start;
}

int main(void) {
    const uint64_t iterations = UINT64_C(10000000);
    volatile uint64_t sink = 0;
    const double b = run_primitive(QBL_PRIMITIVE_B, iterations, &sink);
    const double q = run_primitive(QBL_PRIMITIVE_Q, iterations, &sink);
    const double l = run_primitive(QBL_PRIMITIVE_L, iterations, &sink);
    if (b <= 0.0 || q <= 0.0 || l <= 0.0) return 1;
    printf("{\n");
    printf("  \"iterations_per_primitive\": %" PRIu64 ",\n", iterations);
    printf("  \"b_nanoseconds_per_orthad_step\": %.6f,\n", b * 1e9 / iterations);
    printf("  \"q_nanoseconds_per_orthad_step\": %.6f,\n", q * 1e9 / iterations);
    printf("  \"l_nanoseconds_per_orthad_step\": %.6f,\n", l * 1e9 / iterations);
    printf("  \"b_steps_per_second\": %.3f,\n", iterations / b);
    printf("  \"q_steps_per_second\": %.3f,\n", iterations / q);
    printf("  \"l_steps_per_second\": %.3f,\n", iterations / l);
    printf("  \"sink\": %" PRIu64 "\n", sink);
    printf("}\n");
    return 0;
}
