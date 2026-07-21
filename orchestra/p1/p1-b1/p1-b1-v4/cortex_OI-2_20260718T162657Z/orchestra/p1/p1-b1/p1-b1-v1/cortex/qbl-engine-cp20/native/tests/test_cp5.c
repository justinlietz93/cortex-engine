#include "qbl_abi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(cond, msg) do { if (!(cond)) { \
    fprintf(stderr, "FAIL CP5: %s at %s:%d\n", msg, __FILE__, __LINE__); \
    exit(1); \
} } while (0)

static qbl_orthad_axis_u128 identity_axis(uint64_t u, uint64_t v) {
    const __uint128_t product = (__uint128_t)u * (__uint128_t)v;
    qbl_orthad_axis_u128 axis;
    memset(&axis, 0, sizeof(axis));
    axis.origin_product_lo = (uint64_t)product;
    axis.origin_product_hi = (uint64_t)(product >> 64);
    axis.current_product_lo = axis.origin_product_lo;
    axis.current_product_hi = axis.origin_product_hi;
    axis.flags = QBL_ORTHAD_AXIS_ACTIVE;
    return axis;
}

static qbl_orthad_local_state_u64 initial_state(qbl_orthad_axis_u128 *axes,
                                                 uint64_t capacity) {
    memset(axes, 0, (size_t)capacity * sizeof(*axes));
    axes[0] = identity_axis(1, 1);
    qbl_orthad_local_state_u64 state = {
        1, 1, 0, 0, 0, axes, capacity, 1
    };
    return state;
}

static int same_axis(const qbl_orthad_axis_u128 *a,
                     const qbl_orthad_axis_u128 *b) {
    return memcmp(a, b, sizeof(*a)) == 0;
}

static int same_state(const qbl_orthad_local_state_u64 *a,
                      const qbl_orthad_local_state_u64 *b) {
    return a->u == b->u && a->v == b->v &&
           a->domain == b->domain &&
           a->local_position == b->local_position &&
           a->quarter_turns == b->quarter_turns &&
           a->axis_capacity == b->axis_capacity &&
           a->axis_count == b->axis_count;
}

static char primitive_letter(uint32_t primitive) {
    if (primitive == QBL_PRIMITIVE_B) return 'B';
    if (primitive == QBL_PRIMITIVE_Q) return 'Q';
    if (primitive == QBL_PRIMITIVE_L) return 'L';
    return '?';
}

static void check_first_l_axes(const qbl_orthad_local_state_u64 *state) {
    CHECK(state->domain == 1 && state->axis_count == 2,
          "first L must append exactly one active axis");
    const qbl_orthad_axis_u128 *a0 = &state->axes[0];
    const qbl_orthad_axis_u128 *a1 = &state->axes[1];
    CHECK(a0->origin_product_lo == 1 && a0->origin_product_hi == 0,
          "first axis origin must remain 1");
    CHECK(a0->current_product_lo == 4895 && a0->current_product_hi == 0,
          "first axis current product must be 4895");
    CHECK(a0->phase_quadrant == 1 && a0->flags == QBL_ORTHAD_AXIS_LATCHED,
          "first axis must latch i/4895");
    CHECK(a1->origin_product_lo == 4895 && a1->current_product_lo == 4895,
          "new active axis must open at identity on carried product");
    CHECK(a1->origin_product_hi == 0 && a1->current_product_hi == 0 &&
          a1->phase_quadrant == 0 && a1->flags == QBL_ORTHAD_AXIS_ACTIVE,
          "new axis identity metadata mismatch");
}

static void canonical_and_trace_independence(void) {
    qbl_orthad_axis_u128 axes[8];
    qbl_orthad_local_state_u64 state = initial_state(axes, 8);
    qbl_transition_u64 receipt;
    char word[65];
    memset(word, 0, sizeof(word));

    uint8_t packed[16];
    memset(packed, 0, sizeof(packed));
    qbl_retained_state_u64 oracle = {
        1, 1, 0, 0, 0, packed, 64, 0
    };

    for (uint64_t i = 0; i < 64; ++i) {
        memset(&receipt, 0xA5, sizeof(receipt));
        const uint32_t status = qbl_step_orthad_local_u64(&state, &receipt);
        CHECK(status == QBL_STATUS_OK, "assembly Orthad step failed");
        word[i] = primitive_letter(receipt.primitive);

        qbl_transition_u64 oracle_receipt;
        memset(&oracle_receipt, 0, sizeof(oracle_receipt));
        CHECK(qbl_reference_step_record_u64(&oracle, &oracle_receipt) ==
                  QBL_STATUS_OK,
              "CP4 oracle step failed");
        CHECK(receipt.primitive == oracle_receipt.primitive,
              "transient primitive disagrees with CP4 oracle");
        CHECK(state.u == oracle.u && state.v == oracle.v &&
              state.domain == oracle.domain &&
              state.local_position == oracle.local_position &&
              state.quarter_turns == oracle.quarter_turns,
              "Orthad custody state disagrees with trace oracle");

        /* The receipt is not retained authority. Destroy it before next step. */
        memset(&receipt, 0xCC, sizeof(receipt));

        if (i == 14) {
            check_first_l_axes(&state);
        }
    }
    word[64] = '\0';
    CHECK(strcmp(word,
        "BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB") == 0,
        "canonical 64-prefix mismatch");
    CHECK(word[63] == 'B', "transition 64 must remain B");
    CHECK(state.domain == 2 && state.axis_count == 3,
          "64-prefix must retain three local axes");
    CHECK(state.u == 63245986 && state.v == 102334155 &&
          state.local_position == 8 && state.quarter_turns == 24,
          "64-prefix final custody mismatch");

    CHECK(axes[0].origin_product_lo == 1 &&
          axes[0].current_product_lo == 4895 &&
          axes[0].phase_quadrant == 1 &&
          axes[0].flags == QBL_ORTHAD_AXIS_LATCHED,
          "axis 0 mismatch after 64");
    CHECK(axes[1].origin_product_lo == 4895 &&
          axes[1].current_product_lo == UINT64_C(163427632719) &&
          axes[1].phase_quadrant == 3 &&
          axes[1].flags == QBL_ORTHAD_AXIS_LATCHED,
          "axis 1 mismatch after 64");
    CHECK(axes[2].origin_product_lo == UINT64_C(163427632719) &&
          axes[2].current_product_lo == UINT64_C(6472224534451830) &&
          axes[2].phase_quadrant == 0 &&
          axes[2].flags == QBL_ORTHAD_AXIS_ACTIVE,
          "axis 2 mismatch after 64");

    /* Corrupt and erase the optional trace. Authoritative state is untouched. */
    memset(packed, 0xFF, sizeof(packed));
    CHECK(state.u == 63245986 && axes[2].current_product_lo ==
              UINT64_C(6472224534451830),
          "external trace mutation affected retained state");
}

static void differential_generated(void) {
    uint64_t checked = 0;
    for (uint64_t domain = 0; domain <= 4; ++domain) {
        const uint64_t positions = UINT64_C(6) << domain;
        for (uint64_t k = 0; k < positions; ++k) {
            for (uint64_t u = 1; u <= 24; ++u) {
                for (uint64_t v = u; v <= 24; ++v) {
                    qbl_orthad_axis_u128 a_axes[8];
                    qbl_orthad_axis_u128 r_axes[8];
                    memset(a_axes, 0, sizeof(a_axes));
                    memset(r_axes, 0, sizeof(r_axes));
                    for (uint64_t i = 0; i < domain; ++i) {
                        a_axes[i] = identity_axis(i + 1, i + 1);
                        a_axes[i].flags = QBL_ORTHAD_AXIS_LATCHED;
                        r_axes[i] = a_axes[i];
                    }
                    a_axes[domain] = identity_axis(u, v);
                    a_axes[domain].phase_quadrant = (uint32_t)(k & 3);
                    r_axes[domain] = a_axes[domain];

                    qbl_orthad_local_state_u64 as = {
                        u, v, domain, k, k + domain, a_axes, 8, domain + 1
                    };
                    qbl_orthad_local_state_u64 rs = {
                        u, v, domain, k, k + domain, r_axes, 8, domain + 1
                    };
                    qbl_transition_u64 ar;
                    qbl_transition_u64 rr;
                    memset(&ar, 0x11, sizeof(ar));
                    memset(&rr, 0x22, sizeof(rr));
                    const uint32_t ast = qbl_step_orthad_local_u64(&as, &ar);
                    const uint32_t rst =
                        qbl_reference_step_orthad_local_u64(&rs, &rr);
                    CHECK(ast == rst, "assembly/reference status mismatch");
                    CHECK(same_state(&as, &rs),
                          "assembly/reference state mismatch");
                    CHECK(memcmp(&ar, &rr, sizeof(ar)) == 0,
                          "assembly/reference receipt mismatch");
                    for (uint64_t i = 0; i < as.axis_count; ++i) {
                        CHECK(same_axis(&a_axes[i], &r_axes[i]),
                              "assembly/reference axis mismatch");
                    }
                    ++checked;
                }
            }
        }
    }
    printf("CP5 differential local-Orthad states: %" PRIu64 "\n", checked);
}

static void snapshot_resume_without_word(void) {
    qbl_orthad_axis_u128 direct_axes[8];
    qbl_orthad_axis_u128 resume_axes[8];
    qbl_orthad_local_state_u64 direct = initial_state(direct_axes, 8);
    qbl_transition_u64 receipt;
    for (int i = 0; i < 64; ++i) {
        CHECK(qbl_step_orthad_local_u64(&direct, &receipt) == QBL_STATUS_OK,
              "direct run failed");
    }

    qbl_orthad_local_state_u64 resumed = initial_state(resume_axes, 8);
    for (int i = 0; i < 45; ++i) {
        CHECK(qbl_step_orthad_local_u64(&resumed, &receipt) == QBL_STATUS_OK,
              "prefix run failed");
    }
    qbl_orthad_local_state_u64 snapshot = resumed;
    qbl_orthad_axis_u128 snapshot_axes[8];
    memcpy(snapshot_axes, resume_axes, sizeof(snapshot_axes));
    snapshot.axes = snapshot_axes;
    /* No word or receipt is copied into the snapshot. */
    memset(&receipt, 0xEE, sizeof(receipt));
    for (int i = 45; i < 64; ++i) {
        CHECK(qbl_step_orthad_local_u64(&snapshot, &receipt) == QBL_STATUS_OK,
              "resumed run failed");
        memset(&receipt, 0, sizeof(receipt));
    }
    CHECK(same_state(&direct, &snapshot),
          "wordless snapshot continuation changed custody future");
    CHECK(direct.axis_count == snapshot.axis_count,
          "wordless snapshot axis count mismatch");
    for (uint64_t i = 0; i < direct.axis_count; ++i) {
        CHECK(same_axis(&direct_axes[i], &snapshot_axes[i]),
              "wordless snapshot Orthad future mismatch");
    }
}

static void atomic_failures(void) {
    qbl_orthad_axis_u128 axes[2];
    qbl_orthad_local_state_u64 state = initial_state(axes, 1);
    state.u = 55;
    state.v = 89;
    state.local_position = 5;
    state.quarter_turns = 5;
    axes[0].current_product_lo = 4895;
    axes[0].phase_quadrant = 1;
    const qbl_orthad_local_state_u64 before = state;
    const qbl_orthad_axis_u128 axis_before = axes[0];
    qbl_transition_u64 receipt;
    memset(&receipt, 0x5A, sizeof(receipt));
    qbl_transition_u64 receipt_before = receipt;
    CHECK(qbl_step_orthad_local_u64(&state, &receipt) ==
              QBL_STATUS_ORTHAD_FULL,
          "full Orthad axis storage should reject L");
    CHECK(same_state(&state, &before) && same_axis(&axes[0], &axis_before) &&
          memcmp(&receipt, &receipt_before, sizeof(receipt)) == 0,
          "ORTHAD_FULL must be atomic");

    state = initial_state(axes, 2);
    axes[0].current_product_lo = 2;
    const qbl_orthad_local_state_u64 bad_before = state;
    const qbl_orthad_axis_u128 bad_axis_before = axes[0];
    memset(&receipt, 0x6B, sizeof(receipt));
    receipt_before = receipt;
    CHECK(qbl_step_orthad_local_u64(&state, &receipt) ==
              QBL_STATUS_INVALID_ORTHAD,
          "incoherent active product should reject");
    CHECK(same_state(&state, &bad_before) &&
          same_axis(&axes[0], &bad_axis_before) &&
          memcmp(&receipt, &receipt_before, sizeof(receipt)) == 0,
          "INVALID_ORTHAD must be atomic");
}

int main(void) {
    CHECK(sizeof(qbl_orthad_axis_u128) == QBL_ORTHAD_AXIS_U128_SIZE,
          "axis ABI size");
    CHECK(sizeof(qbl_orthad_local_state_u64) ==
              QBL_ORTHAD_LOCAL_STATE_U64_SIZE,
          "state ABI size");
    CHECK(qbl_kernel_orthad_axis_size() == QBL_ORTHAD_AXIS_U128_SIZE,
          "assembly axis ABI probe");
    CHECK(qbl_kernel_orthad_local_state_size() ==
              QBL_ORTHAD_LOCAL_STATE_U64_SIZE,
          "assembly state ABI probe");

    canonical_and_trace_independence();
    differential_generated();
    snapshot_resume_without_word();
    atomic_failures();

    puts("CP5 canonical local Orthad: first axis latches i/4895");
    puts("CP5 trace independence: PASS");
    puts("CP5 wordless snapshot continuation: PASS");
    puts("PASS CP5 transient primitive -> retained local Orthad mutation");
    return 0;
}
