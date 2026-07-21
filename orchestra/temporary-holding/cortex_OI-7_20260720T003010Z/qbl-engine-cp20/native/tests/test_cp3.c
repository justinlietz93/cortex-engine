#include "qbl_abi.h"

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition, ...)                                                   \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__);              \
            fprintf(stderr, __VA_ARGS__);                                       \
            fputc('\n', stderr);                                                \
            return 1;                                                           \
        }                                                                       \
    } while (0)

static int state_equal(const qbl_custody_state_u64 *lhs,
                       const qbl_custody_state_u64 *rhs) {
    return memcmp(lhs, rhs, sizeof(*lhs)) == 0;
}

static int transition_equal(const qbl_transition_u64 *lhs,
                            const qbl_transition_u64 *rhs) {
    return memcmp(lhs, rhs, sizeof(*lhs)) == 0;
}

static const char *primitive_name(uint32_t primitive) {
    switch (primitive) {
    case QBL_PRIMITIVE_B:
        return "B";
    case QBL_PRIMITIVE_Q:
        return "Q";
    case QBL_PRIMITIVE_L:
        return "L";
    default:
        return "NONE";
    }
}

static char primitive_letter(uint32_t primitive) {
    switch (primitive) {
    case QBL_PRIMITIVE_B:
        return 'B';
    case QBL_PRIMITIVE_Q:
        return 'Q';
    case QBL_PRIMITIVE_L:
        return 'L';
    default:
        return '?';
    }
}

static int test_transition_abi(void) {
    CHECK(qbl_kernel_transition_size() == sizeof(qbl_transition_u64),
          "transition size mismatch");
    CHECK(qbl_kernel_transition_align() == _Alignof(qbl_transition_u64),
          "transition alignment mismatch");
    CHECK(qbl_kernel_transition_primitive_offset() ==
              offsetof(qbl_transition_u64, primitive),
          "transition.primitive offset mismatch");
    CHECK(qbl_kernel_transition_reason_offset() ==
              offsetof(qbl_transition_u64, reason),
          "transition.reason offset mismatch");
    CHECK(qbl_kernel_transition_state_changed_offset() ==
              offsetof(qbl_transition_u64, state_changed),
          "transition.state_changed offset mismatch");
    CHECK(qbl_kernel_transition_before_phase_positions_offset() ==
              offsetof(qbl_transition_u64, before_phase_positions),
          "transition.before_phase_positions offset mismatch");
    CHECK(qbl_kernel_transition_before_global_position_offset() ==
              offsetof(qbl_transition_u64, before_global_position),
          "transition.before_global_position offset mismatch");
    CHECK(qbl_kernel_transition_before_capacity_exponent_offset() ==
              offsetof(qbl_transition_u64, before_capacity_exponent),
          "transition.before_capacity_exponent offset mismatch");
    CHECK(qbl_kernel_transition_after_phase_positions_offset() ==
              offsetof(qbl_transition_u64, after_phase_positions),
          "transition.after_phase_positions offset mismatch");
    CHECK(qbl_kernel_transition_after_global_position_offset() ==
              offsetof(qbl_transition_u64, after_global_position),
          "transition.after_global_position offset mismatch");
    CHECK(qbl_kernel_transition_after_capacity_exponent_offset() ==
              offsetof(qbl_transition_u64, after_capacity_exponent),
          "transition.after_capacity_exponent offset mismatch");
    CHECK(qbl_kernel_transition_before_product_lo_offset() ==
              offsetof(qbl_transition_u64, before_product_lo),
          "transition.before_product_lo offset mismatch");
    CHECK(qbl_kernel_transition_before_product_hi_offset() ==
              offsetof(qbl_transition_u64, before_product_hi),
          "transition.before_product_hi offset mismatch");
    CHECK(qbl_kernel_transition_after_product_lo_offset() ==
              offsetof(qbl_transition_u64, after_product_lo),
          "transition.after_product_lo offset mismatch");
    CHECK(qbl_kernel_transition_after_product_hi_offset() ==
              offsetof(qbl_transition_u64, after_product_hi),
          "transition.after_product_hi offset mismatch");
    return 0;
}

static qbl_transition_u64 transition_sentinel(void) {
    qbl_transition_u64 value;
    memset(&value, 0xa5, sizeof(value));
    return value;
}

static int test_failure_atomicity(void) {
    qbl_custody_state_u64 state = {1, 1, 0, 0, 0};
    qbl_transition_u64 receipt = transition_sentinel();
    const qbl_custody_state_u64 state_before = state;
    const qbl_transition_u64 receipt_before = receipt;

    CHECK(qbl_step_u64(NULL, &receipt) == QBL_STATUS_NULL,
          "NULL state did not return NULL");
    CHECK(transition_equal(&receipt, &receipt_before),
          "receipt mutated on NULL state");

    CHECK(qbl_step_u64(&state, NULL) == QBL_STATUS_NULL,
          "NULL receipt did not return NULL");
    CHECK(state_equal(&state, &state_before),
          "state mutated on NULL receipt");

    union {
        qbl_custody_state_u64 state;
        qbl_transition_u64 receipt;
    } alias;
    memset(&alias, 0, sizeof(alias));
    alias.state.u = 1;
    alias.state.v = 1;
    CHECK(qbl_step_u64(&alias.state, &alias.receipt) ==
              QBL_STATUS_INVALID_STATE,
          "exact alias was not rejected");

    const qbl_custody_state_u64 invalid_states[] = {
        {0, 1, 0, 0, 0},
        {8, 5, 0, 0, 0},
        {1, 1, 0, 6, 0},
        {1, 1, 60, 0, 0},
    };
    const uint32_t expected[] = {
        QBL_STATUS_INVALID_PAIR,
        QBL_STATUS_INVALID_PAIR,
        QBL_STATUS_INVALID_STATE,
        QBL_STATUS_DOMAIN_RANGE,
    };
    for (size_t i = 0; i < sizeof(invalid_states) / sizeof(invalid_states[0]);
         ++i) {
        state = invalid_states[i];
        receipt = transition_sentinel();
        const qbl_custody_state_u64 before_state = state;
        const qbl_transition_u64 before_receipt = receipt;
        CHECK(qbl_step_u64(&state, &receipt) == expected[i],
              "invalid case %zu status mismatch", i);
        CHECK(state_equal(&state, &before_state),
              "state mutated on invalid case %zu", i);
        CHECK(transition_equal(&receipt, &before_receipt),
              "receipt mutated on invalid case %zu", i);
    }

    state = (qbl_custody_state_u64){UINT64_C(1) << 63,
                                    UINT64_C(1) << 63, 4, 0, 0};
    receipt = transition_sentinel();
    {
        const qbl_custody_state_u64 before_state = state;
        const qbl_transition_u64 before_receipt = receipt;
        CHECK(qbl_step_u64(&state, &receipt) ==
                  QBL_STATUS_NEEDS_WIDE_PAIR,
              "wide-pair requirement status mismatch");
        CHECK(state_equal(&state, &before_state),
              "state mutated on wide-pair requirement");
        CHECK(transition_equal(&receipt, &before_receipt),
              "receipt mutated on wide-pair requirement");
    }

    state = (qbl_custody_state_u64){1, 2, 0, 0, UINT64_MAX};
    receipt = transition_sentinel();
    {
        const qbl_custody_state_u64 before_state = state;
        const qbl_transition_u64 before_receipt = receipt;
        CHECK(qbl_step_u64(&state, &receipt) == QBL_STATUS_OVERFLOW,
              "quarter-turn overflow status mismatch");
        CHECK(state_equal(&state, &before_state),
              "state mutated on quarter-turn overflow");
        CHECK(transition_equal(&receipt, &before_receipt),
              "receipt mutated on quarter-turn overflow");
    }
    return 0;
}

static int test_individual_primitives(void) {
    qbl_transition_u64 receipt;

    qbl_custody_state_u64 b_state = {34, 55, 0, 5, UINT64_MAX};
    CHECK(qbl_step_u64(&b_state, &receipt) == QBL_STATUS_OK,
          "B step failed");
    CHECK(receipt.primitive == QBL_PRIMITIVE_B,
          "B state selected %s", primitive_name(receipt.primitive));
    CHECK(receipt.reason == QBL_REASON_B_FINAL_CROSSING,
          "B crossing reason mismatch");
    CHECK(b_state.u == 55 && b_state.v == 89,
          "B pair mutation mismatch");
    CHECK(b_state.domain == 0 && b_state.local_position == 5,
          "B changed domain or local position");
    CHECK(b_state.quarter_turns == UINT64_MAX,
          "B changed quarter-turn carry");
    CHECK(receipt.before_product_lo == 1870 &&
              receipt.after_product_lo == 4895,
          "B receipt products mismatch");

    qbl_custody_state_u64 q_state = {1, 2, 0, 0, 17};
    CHECK(qbl_step_u64(&q_state, &receipt) == QBL_STATUS_OK,
          "Q step failed");
    CHECK(receipt.primitive == QBL_PRIMITIVE_Q,
          "Q state selected %s", primitive_name(receipt.primitive));
    CHECK(q_state.u == 1 && q_state.v == 2,
          "Q changed pair");
    CHECK(q_state.domain == 0 && q_state.local_position == 1,
          "Q position mutation mismatch");
    CHECK(q_state.quarter_turns == 18,
          "Q quarter-turn mutation mismatch");
    CHECK(receipt.before_global_position == 1 &&
              receipt.after_global_position == 2,
          "Q global-position receipt mismatch");

    qbl_custody_state_u64 l_state = {55, 89, 0, 5, UINT64_MAX};
    CHECK(qbl_step_u64(&l_state, &receipt) == QBL_STATUS_OK,
          "L step failed");
    CHECK(receipt.primitive == QBL_PRIMITIVE_L,
          "L state selected %s", primitive_name(receipt.primitive));
    CHECK(l_state.u == 55 && l_state.v == 89,
          "L changed pair");
    CHECK(l_state.domain == 1 && l_state.local_position == 0,
          "L domain transition mismatch");
    CHECK(l_state.quarter_turns == UINT64_MAX,
          "L changed quarter-turn carry");
    CHECK(receipt.before_phase_positions == 6 &&
              receipt.after_phase_positions == 12,
          "L phase-position capacity receipt mismatch");
    CHECK(receipt.before_global_position == 6 &&
              receipt.after_global_position == 7,
          "L global-position receipt mismatch");
    return 0;
}

static int compare_one(qbl_custody_state_u64 input) {
    qbl_custody_state_u64 assembly_state = input;
    qbl_custody_state_u64 reference_state = input;
    qbl_transition_u64 assembly_receipt = transition_sentinel();
    qbl_transition_u64 reference_receipt = transition_sentinel();

    const uint32_t assembly_status =
        qbl_step_u64(&assembly_state, &assembly_receipt);
    const uint32_t reference_status =
        qbl_reference_step_u64(&reference_state, &reference_receipt);
    CHECK(assembly_status == reference_status,
          "status mismatch A=%" PRIu64 " k=%" PRIu64 " q=(%" PRIu64
          ",%" PRIu64 ") qt=%" PRIu64 ": asm=%" PRIu32
          " ref=%" PRIu32,
          input.domain, input.local_position, input.u, input.v,
          input.quarter_turns, assembly_status, reference_status);
    CHECK(state_equal(&assembly_state, &reference_state),
          "state mismatch A=%" PRIu64 " k=%" PRIu64 " q=(%" PRIu64
          ",%" PRIu64 ")",
          input.domain, input.local_position, input.u, input.v);
    CHECK(transition_equal(&assembly_receipt, &reference_receipt),
          "receipt mismatch A=%" PRIu64 " k=%" PRIu64 " q=(%" PRIu64
          ",%" PRIu64 ") status=%" PRIu32,
          input.domain, input.local_position, input.u, input.v,
          assembly_status);
    return 0;
}

static int test_exhaustive_differential(void) {
    uint64_t checked = 0;
    for (uint64_t domain = 0; domain <= 4; ++domain) {
        const uint64_t phase_positions = UINT64_C(6) << domain;
        for (uint64_t k = 0; k < phase_positions; ++k) {
            for (uint64_t u = 1; u <= 64; ++u) {
                for (uint64_t v = u; v <= 64; ++v) {
                    qbl_custody_state_u64 state = {
                        u, v, domain, k, domain + k + u + v};
                    CHECK(compare_one(state) == 0,
                          "exhaustive differential failure");
                    ++checked;
                }
            }
        }
    }
    printf("CP3 exhaustive differential states: %" PRIu64 "\n", checked);
    return 0;
}

static uint64_t rng_state = UINT64_C(0x9e3779b97f4a7c15);

static uint64_t next_random(void) {
    uint64_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    rng_state = x;
    return x;
}

static int test_generated_differential(void) {
    const uint64_t cases = 250000;
    for (uint64_t i = 0; i < cases; ++i) {
        const uint64_t domain = next_random() % 9;
        const uint64_t phase_positions = UINT64_C(6) << domain;
        const uint64_t k = next_random() % phase_positions;
        uint64_t u = next_random();
        uint64_t v = next_random();
        if (u == 0) {
            u = 1;
        }
        if (v == 0) {
            v = 1;
        }
        if (u > v) {
            const uint64_t tmp = u;
            u = v;
            v = tmp;
        }
        const qbl_custody_state_u64 state = {
            u, v, domain, k, next_random()};
        CHECK(compare_one(state) == 0,
              "generated differential failure at case %" PRIu64, i);
    }
    printf("CP3 generated differential states: %" PRIu64 "\n", cases);
    return 0;
}

static int test_inspect_step_agreement(void) {
    qbl_custody_state_u64 state = {1, 1, 0, 0, 0};
    for (uint64_t i = 0; i < 64; ++i) {
        qbl_inspection_u64 inspection;
        qbl_transition_u64 receipt;
        CHECK(qbl_inspect_u64(&state, &inspection) == QBL_STATUS_OK,
              "inspection failed at transition %" PRIu64, i + 1);
        const qbl_custody_state_u64 before = state;
        CHECK(qbl_step_u64(&state, &receipt) == QBL_STATUS_OK,
              "step failed at transition %" PRIu64, i + 1);
        CHECK(receipt.primitive == inspection.primitive,
              "inspect/step primitive mismatch at transition %" PRIu64,
              i + 1);
        CHECK(receipt.reason == inspection.reason,
              "inspect/step reason mismatch at transition %" PRIu64,
              i + 1);
        CHECK(receipt.before_global_position == inspection.global_position,
              "inspect/step j mismatch at transition %" PRIu64, i + 1);
        CHECK(receipt.before_capacity_exponent ==
                  inspection.capacity_exponent,
              "inspect/step capacity mismatch at transition %" PRIu64,
              i + 1);
        CHECK(!state_equal(&before, &state),
              "successful step did not change state at transition %" PRIu64,
              i + 1);
    }
    return 0;
}

static int test_canonical_first_domain_trace(void) {
    qbl_custody_state_u64 state = {1, 1, 0, 0, 0};
    char word[17];
    qbl_transition_u64 receipt;

    for (size_t i = 0; i < 15; ++i) {
        CHECK(qbl_step_u64(&state, &receipt) == QBL_STATUS_OK,
              "canonical step %zu failed", i + 1);
        word[i] = primitive_letter(receipt.primitive);
    }
    word[15] = '\0';
    CHECK(strcmp(word, "BQQBBBQBQBBQBBL") == 0,
          "first-domain word mismatch: %s", word);
    CHECK(state.domain == 1 && state.local_position == 0,
          "post-L domain state mismatch");
    CHECK(state.u == 55 && state.v == 89,
          "post-L pair mismatch");
    CHECK(state.quarter_turns == 5,
          "post-L quarter-turn carry mismatch");

    CHECK(qbl_step_u64(&state, &receipt) == QBL_STATUS_OK,
          "first Domain-1 step failed");
    CHECK(receipt.primitive == QBL_PRIMITIVE_B,
          "first Domain-1 primitive was not B");
    CHECK(state.u == 89 && state.v == 144,
          "first Domain-1 pair mismatch");
    puts("CP3 canonical trace: BQQBBBQBQBBQBBL then B -> (89,144)");
    return 0;
}

static int test_no_fixed_64_transition(void) {
    static const char expected[] =
        "BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB";
    qbl_custody_state_u64 state = {1, 1, 0, 0, 0};
    char word[65];
    qbl_transition_u64 receipt;
    uint64_t l_count = 0;
    uint64_t l_positions[4] = {0, 0, 0, 0};

    for (uint64_t i = 0; i < 64; ++i) {
        CHECK(qbl_step_u64(&state, &receipt) == QBL_STATUS_OK,
              "64-prefix step failed at %" PRIu64, i + 1);
        word[i] = primitive_letter(receipt.primitive);
        if (receipt.primitive == QBL_PRIMITIVE_L) {
            CHECK(l_count < 4, "unexpectedly many L transitions");
            l_positions[l_count++] = i + 1;
        }
    }
    word[64] = '\0';

    CHECK(strcmp(word, expected) == 0,
          "64-prefix word mismatch: %s", word);
    CHECK(word[63] == 'B',
          "transition 64 was incorrectly forced to %c", word[63]);
    CHECK(l_count == 2 && l_positions[0] == 15 && l_positions[1] == 45,
          "L positions mismatch: count=%" PRIu64 " first=%" PRIu64
          " second=%" PRIu64,
          l_count, l_positions[0], l_positions[1]);
    CHECK(state.domain == 2 && state.local_position == 8,
          "state after transition 64 has wrong domain/position");
    CHECK(state.u == 63245986 && state.v == 102334155,
          "state after transition 64 has wrong pair (%" PRIu64
          ",%" PRIu64 ")",
          state.u, state.v);
    CHECK(state.quarter_turns == 24,
          "state after transition 64 has wrong quarter-turn count");
    puts("CP3 no-cadence control: transition 64 is B; L occurs at 15 and 45");
    return 0;
}

int main(void) {
    CHECK(test_transition_abi() == 0, "transition ABI failed");
    CHECK(test_failure_atomicity() == 0, "failure atomicity failed");
    CHECK(test_individual_primitives() == 0,
          "individual primitive semantics failed");
    CHECK(test_exhaustive_differential() == 0,
          "exhaustive differential failed");
    CHECK(test_generated_differential() == 0,
          "generated differential failed");
    CHECK(test_inspect_step_agreement() == 0,
          "inspect/step agreement failed");
    CHECK(test_canonical_first_domain_trace() == 0,
          "canonical trace failed");
    CHECK(test_no_fixed_64_transition() == 0,
          "no-fixed-cadence control failed");

    puts("PASS CP3 atomic primitive custody transition");
    return 0;
}
