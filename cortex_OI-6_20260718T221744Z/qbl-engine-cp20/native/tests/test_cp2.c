#include "qbl_abi.h"

#include <inttypes.h>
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

static int inspection_equal(const qbl_inspection_u64 *lhs,
                            const qbl_inspection_u64 *rhs) {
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

static int test_cp2_abi_probe(void) {
    CHECK(qbl_kernel_inspect_state_size() == sizeof(qbl_inspect_state_u64),
          "state size mismatch");
    CHECK(qbl_kernel_inspect_state_align() == _Alignof(qbl_inspect_state_u64),
          "state align mismatch");
    CHECK(qbl_kernel_inspect_state_u_offset() ==
              offsetof(qbl_inspect_state_u64, u),
          "state.u offset mismatch");
    CHECK(qbl_kernel_inspect_state_v_offset() ==
              offsetof(qbl_inspect_state_u64, v),
          "state.v offset mismatch");
    CHECK(qbl_kernel_inspect_state_domain_offset() ==
              offsetof(qbl_inspect_state_u64, domain),
          "state.domain offset mismatch");
    CHECK(qbl_kernel_inspect_state_local_position_offset() ==
              offsetof(qbl_inspect_state_u64, local_position),
          "state.local_position offset mismatch");
    CHECK(qbl_kernel_inspect_state_quarter_turns_offset() ==
              offsetof(qbl_inspect_state_u64, quarter_turns),
          "state.quarter_turns offset mismatch");

    CHECK(qbl_kernel_inspection_size() == sizeof(qbl_inspection_u64),
          "inspection size mismatch");
    CHECK(qbl_kernel_inspection_align() == _Alignof(qbl_inspection_u64),
          "inspection align mismatch");
    CHECK(qbl_kernel_inspection_primitive_offset() ==
              offsetof(qbl_inspection_u64, primitive),
          "inspection.primitive offset mismatch");
    CHECK(qbl_kernel_inspection_reason_offset() ==
              offsetof(qbl_inspection_u64, reason),
          "inspection.reason offset mismatch");
    CHECK(qbl_kernel_inspection_can_b_offset() ==
              offsetof(qbl_inspection_u64, can_b),
          "inspection.can_b offset mismatch");
    CHECK(qbl_kernel_inspection_can_q_offset() ==
              offsetof(qbl_inspection_u64, can_q),
          "inspection.can_q offset mismatch");
    CHECK(qbl_kernel_inspection_terminal_position_offset() ==
              offsetof(qbl_inspection_u64, terminal_position),
          "inspection.terminal_position offset mismatch");
    CHECK(qbl_kernel_inspection_phase_positions_offset() ==
              offsetof(qbl_inspection_u64, phase_positions),
          "inspection.phase_positions offset mismatch");
    CHECK(qbl_kernel_inspection_global_position_offset() ==
              offsetof(qbl_inspection_u64, global_position),
          "inspection.global_position offset mismatch");
    CHECK(qbl_kernel_inspection_capacity_exponent_offset() ==
              offsetof(qbl_inspection_u64, capacity_exponent),
          "inspection.capacity_exponent offset mismatch");
    CHECK(qbl_kernel_inspection_next_u_offset() ==
              offsetof(qbl_inspection_u64, next_u),
          "inspection.next_u offset mismatch");
    CHECK(qbl_kernel_inspection_next_v_offset() ==
              offsetof(qbl_inspection_u64, next_v),
          "inspection.next_v offset mismatch");
    CHECK(qbl_kernel_inspection_current_product_lo_offset() ==
              offsetof(qbl_inspection_u64, current_product_lo),
          "inspection.current_product_lo offset mismatch");
    CHECK(qbl_kernel_inspection_current_product_hi_offset() ==
              offsetof(qbl_inspection_u64, current_product_hi),
          "inspection.current_product_hi offset mismatch");
    CHECK(qbl_kernel_inspection_candidate_product_lo_offset() ==
              offsetof(qbl_inspection_u64, candidate_product_lo),
          "inspection.candidate_product_lo offset mismatch");
    CHECK(qbl_kernel_inspection_candidate_product_hi_offset() ==
              offsetof(qbl_inspection_u64, candidate_product_hi),
          "inspection.candidate_product_hi offset mismatch");
    return 0;
}

static int test_failure_atomicity(void) {
    const qbl_inspection_u64 sentinel = {
        UINT32_C(0x11111111), UINT32_C(0x22222222),
        UINT32_C(0x33333333), UINT32_C(0x44444444),
        UINT32_C(0x55555555), UINT32_C(0x66666666),
        UINT64_C(0x7777777777777777), UINT64_C(0x8888888888888888),
        UINT64_C(0x9999999999999999), UINT64_C(0xaaaaaaaaaaaaaaaa),
        UINT64_C(0xbbbbbbbbbbbbbbbb), UINT64_C(0xcccccccccccccccc),
        UINT64_C(0xdddddddddddddddd), UINT64_C(0xeeeeeeeeeeeeeeee),
        UINT64_C(0xffffffffffffffff)};

    qbl_inspection_u64 output = sentinel;
    CHECK(qbl_inspect_u64(NULL, &output) == QBL_STATUS_NULL,
          "NULL state status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on NULL state");

    const qbl_inspect_state_u64 valid = {1, 1, 0, 0, 0};
    CHECK(qbl_inspect_u64(&valid, NULL) == QBL_STATUS_NULL,
          "NULL output status mismatch");

    const qbl_inspect_state_u64 zero = {0, 1, 0, 0, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&zero, &output) == QBL_STATUS_INVALID_PAIR,
          "zero pair status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on invalid pair");

    const qbl_inspect_state_u64 reversed = {8, 5, 0, 0, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&reversed, &output) == QBL_STATUS_INVALID_PAIR,
          "reversed pair status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on reversed pair");

    const qbl_inspect_state_u64 bad_k = {1, 1, 0, 6, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&bad_k, &output) == QBL_STATUS_INVALID_STATE,
          "out-of-range k status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on invalid k");

    const qbl_inspect_state_u64 bad_domain = {1, 1, 60, 0, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&bad_domain, &output) == QBL_STATUS_DOMAIN_RANGE,
          "domain-range status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on domain range failure");

    const qbl_inspect_state_u64 blocked_without_candidate = {
        UINT64_MAX - 1, UINT64_MAX, 0, 0, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&blocked_without_candidate, &output) ==
              QBL_STATUS_OK,
          "blocked overflowing candidate was not decided from retained state");
    CHECK(output.primitive == QBL_PRIMITIVE_Q,
          "blocked overflowing candidate did not select Q");
    CHECK(output.next_u == 0 && output.next_v == 0,
          "unevaluated overflowing candidate was exposed");

    const qbl_inspect_state_u64 needs_wide = {
        UINT64_C(1) << 63, UINT64_C(1) << 63, 4, 0, 0};
    output = sentinel;
    CHECK(qbl_inspect_u64(&needs_wide, &output) ==
              QBL_STATUS_NEEDS_WIDE_PAIR,
          "wide-pair status mismatch");
    CHECK(inspection_equal(&output, &sentinel),
          "output mutated on wide-pair requirement");
    return 0;
}

typedef struct trace_case {
    qbl_inspect_state_u64 state;
    uint32_t primitive;
    uint32_t reason;
    uint64_t phase_positions;
    uint64_t global_position;
    uint64_t capacity_exponent;
    uint32_t can_b;
    uint32_t can_q;
    uint32_t terminal;
} trace_case;

static int test_first_domain_inspection_trace(void) {
    static const trace_case cases[] = {
        {{1, 1, 0, 0, 0}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 1, 1, 1, 1, 0},
        {{1, 2, 0, 0, 0}, QBL_PRIMITIVE_Q,
         QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE, 6, 1, 1, 0, 1, 0},
        {{1, 2, 0, 1, 1}, QBL_PRIMITIVE_Q,
         QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE, 6, 2, 2, 0, 1, 0},
        {{1, 2, 0, 2, 2}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 3, 6, 1, 1, 0},
        {{2, 3, 0, 2, 2}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 3, 6, 1, 1, 0},
        {{3, 5, 0, 2, 2}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 3, 6, 1, 1, 0},
        {{5, 8, 0, 2, 2}, QBL_PRIMITIVE_Q,
         QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE, 6, 3, 6, 0, 1, 0},
        {{5, 8, 0, 3, 3}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 4, 8, 1, 1, 0},
        {{8, 13, 0, 3, 3}, QBL_PRIMITIVE_Q,
         QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE, 6, 4, 8, 0, 1, 0},
        {{8, 13, 0, 4, 4}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 5, 10, 1, 1, 0},
        {{13, 21, 0, 4, 4}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 6, 5, 10, 1, 1, 0},
        {{21, 34, 0, 4, 4}, QBL_PRIMITIVE_Q,
         QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE, 6, 5, 10, 0, 1, 0},
        {{21, 34, 0, 5, 5}, QBL_PRIMITIVE_B,
         QBL_REASON_B_FINAL_CROSSING, 6, 6, 12, 1, 0, 1},
        {{34, 55, 0, 5, 5}, QBL_PRIMITIVE_B,
         QBL_REASON_B_FINAL_CROSSING, 6, 6, 12, 1, 0, 1},
        {{55, 89, 0, 5, 5}, QBL_PRIMITIVE_L,
         QBL_REASON_L_DOMAIN_SATURATED, 6, 6, 12, 0, 0, 1},
        {{55, 89, 1, 0, 5}, QBL_PRIMITIVE_B,
         QBL_REASON_B_NEXT_WITHIN_CAPACITY, 12, 7, 14, 1, 1, 0},
    };

    char word[sizeof(cases) + 1];
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        const qbl_inspect_state_u64 before = cases[i].state;
        qbl_inspection_u64 got;
        memset(&got, 0xa5, sizeof(got));
        const uint32_t status = qbl_inspect_u64(&cases[i].state, &got);
        CHECK(status == QBL_STATUS_OK, "trace case %zu status=%" PRIu32,
              i, status);
        CHECK(memcmp(&before, &cases[i].state, sizeof(before)) == 0,
              "inspection mutated state at case %zu", i);
        CHECK(got.primitive == cases[i].primitive,
              "case %zu primitive=%s expected=%s", i,
              primitive_name(got.primitive),
              primitive_name(cases[i].primitive));
        CHECK(got.reason == cases[i].reason,
              "case %zu reason=%" PRIu32 " expected=%" PRIu32,
              i, got.reason, cases[i].reason);
        CHECK(got.phase_positions == cases[i].phase_positions,
              "case %zu N mismatch", i);
        CHECK(got.global_position == cases[i].global_position,
              "case %zu j mismatch", i);
        CHECK(got.capacity_exponent == cases[i].capacity_exponent,
              "case %zu capacity exponent mismatch", i);
        CHECK(got.can_b == cases[i].can_b && got.can_q == cases[i].can_q,
              "case %zu admissibility flags mismatch", i);
        CHECK(got.terminal_position == cases[i].terminal,
              "case %zu terminal flag mismatch", i);
        word[i] = got.primitive == QBL_PRIMITIVE_B ? 'B'
                  : got.primitive == QBL_PRIMITIVE_Q ? 'Q'
                                                     : 'L';
    }
    word[sizeof(cases) / sizeof(cases[0])] = '\0';
    CHECK(strcmp(word, "BQQBBBQBQBBQBBLB") == 0,
          "inspection trace word mismatch: %s", word);
    puts("inspection boundary trace: BQQBBBQBQBBQBBLB");
    return 0;
}

static int test_phase_is_carried_but_not_a_selector(void) {
    const qbl_inspect_state_u64 phase_zero = {8, 13, 0, 4, 0};
    const qbl_inspect_state_u64 phase_large = {
        8, 13, 0, 4, UINT64_MAX};
    qbl_inspection_u64 first;
    qbl_inspection_u64 second;
    CHECK(qbl_inspect_u64(&phase_zero, &first) == QBL_STATUS_OK,
          "phase-zero inspection failed");
    CHECK(qbl_inspect_u64(&phase_large, &second) == QBL_STATUS_OK,
          "large-phase inspection failed");
    CHECK(inspection_equal(&first, &second),
          "quarter-turn carry incorrectly changed primitive selection");
    return 0;
}

static int test_terminal_crossing_negative_control(void) {
    qbl_inspection_u64 got;
    const qbl_inspect_state_u64 terminal = {34, 55, 0, 5, 5};
    CHECK(qbl_inspect_u64(&terminal, &got) == QBL_STATUS_OK,
          "terminal crossing inspection failed");
    CHECK(got.primitive == QBL_PRIMITIVE_B,
          "terminal crossing did not admit B");
    CHECK(got.current_product_lo == 1870,
          "terminal current product mismatch");
    CHECK(got.candidate_product_lo == 4895,
          "terminal candidate product mismatch");
    CHECK(got.capacity_exponent == 12,
          "terminal capacity exponent mismatch");
    CHECK(got.candidate_product_lo > (UINT64_C(1) << got.capacity_exponent),
          "negative control did not cross capacity");

    const qbl_inspect_state_u64 nonterminal = {34, 55, 0, 4, 4};
    CHECK(qbl_inspect_u64(&nonterminal, &got) == QBL_STATUS_OK,
          "nonterminal control inspection failed");
    CHECK(got.primitive == QBL_PRIMITIVE_Q,
          "nonterminal candidate rule incorrectly admitted B");
    return 0;
}


static int test_u128_capacity_boundaries(void) {
    qbl_inspection_u64 got;

    const qbl_inspect_state_u64 below_2_64 = {
        UINT64_C(1) << 31, UINT64_C(1) << 31, 2, 13, 0};
    CHECK(qbl_inspect_u64(&below_2_64, &got) == QBL_STATUS_OK,
          "2^64 lower-bound inspection failed");
    CHECK(got.global_position == 32 && got.capacity_exponent == 64,
          "2^64 capacity address mismatch");
    CHECK(got.primitive == QBL_PRIMITIVE_B,
          "candidate below 2^64 was not admitted");
    CHECK(got.candidate_product_hi == 0 &&
              got.candidate_product_lo == (UINT64_C(1) << 63),
          "candidate below 2^64 product mismatch");

    const qbl_inspect_state_u64 at_current_2_64 = {
        UINT64_C(1) << 32, UINT64_C(1) << 32, 2, 13, 0};
    CHECK(qbl_inspect_u64(&at_current_2_64, &got) == QBL_STATUS_OK,
          "2^64 equality inspection failed");
    CHECK(got.current_product_hi == 1 && got.current_product_lo == 0,
          "current product 2^64 mismatch");
    CHECK(got.primitive == QBL_PRIMITIVE_Q,
          "candidate above capacity did not block B");

    const qbl_inspect_state_u64 exponent_128 = {
        UINT64_C(1) << 62, UINT64_C(1) << 62, 3, 21, 0};
    CHECK(qbl_inspect_u64(&exponent_128, &got) == QBL_STATUS_OK,
          "2^128-capacity inspection failed");
    CHECK(got.global_position == 64 && got.capacity_exponent == 128,
          "2^128 capacity address mismatch");
    CHECK(got.primitive == QBL_PRIMITIVE_B,
          "representable candidate below 2^128 was not admitted");
    CHECK(got.candidate_product_hi == (UINT64_C(1) << 61) &&
              got.candidate_product_lo == 0,
          "2^125 candidate product mismatch");

    const qbl_inspect_state_u64 max_domain = {1, 1, 59, 0, 0};
    CHECK(qbl_inspect_u64(&max_domain, &got) == QBL_STATUS_OK,
          "maximum u64-profile domain was rejected");
    CHECK(got.phase_positions == (UINT64_C(6) << 59),
          "maximum-domain N mismatch");
    CHECK(got.global_position == (UINT64_C(6) << 59) - 5,
          "maximum-domain j mismatch");
    CHECK(got.capacity_exponent ==
              2 * ((UINT64_C(6) << 59) - UINT64_C(5)),
          "maximum-domain exponent mismatch");
    return 0;
}

static int test_exhaustive_reference_equivalence(void) {
    uint64_t checked = 0;
    for (uint64_t domain = 0; domain <= 5; ++domain) {
        const uint64_t n = UINT64_C(6) << domain;
        for (uint64_t k = 0; k < n; ++k) {
            for (uint64_t u = 1; u <= 64; ++u) {
                for (uint64_t v = u; v <= 64; ++v) {
                    const qbl_inspect_state_u64 state = {
                        u, v, domain, k, k + domain};
                    qbl_inspection_u64 assembly_output;
                    qbl_inspection_u64 reference_output;
                    memset(&assembly_output, 0x5a, sizeof(assembly_output));
                    memset(&reference_output, 0xa5, sizeof(reference_output));
                    const uint32_t assembly_status =
                        qbl_inspect_u64(&state, &assembly_output);
                    const uint32_t reference_status =
                        qbl_reference_inspect_u64(&state, &reference_output);
                    CHECK(assembly_status == reference_status,
                          "status mismatch A=%" PRIu64 " k=%" PRIu64
                          " q=(%" PRIu64 ",%" PRIu64 ")",
                          domain, k, u, v);
                    CHECK(inspection_equal(&assembly_output, &reference_output),
                          "output mismatch A=%" PRIu64 " k=%" PRIu64
                          " q=(%" PRIu64 ",%" PRIu64 ")",
                          domain, k, u, v);
                    ++checked;
                }
            }
        }
    }
    printf("exhaustive CP2 inspection cases: %" PRIu64 "\n", checked);
    return 0;
}

static uint64_t xorshift64(uint64_t *state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *state = x;
    return x;
}

static int test_deterministic_generated_equivalence(void) {
    uint64_t generator = UINT64_C(0x51a7c0de9b13f247);
    const uint64_t cases = UINT64_C(250000);
    for (uint64_t i = 0; i < cases; ++i) {
        const uint64_t domain = xorshift64(&generator) % 21;
        const uint64_t n = UINT64_C(6) << domain;
        const uint64_t k = xorshift64(&generator) % n;
        uint64_t u = 1 + (xorshift64(&generator) % UINT64_C(1000000000));
        uint64_t v = 1 + (xorshift64(&generator) % UINT64_C(1000000000));
        if (u > v) {
            const uint64_t temporary = u;
            u = v;
            v = temporary;
        }
        const qbl_inspect_state_u64 state = {
            u, v, domain, k, xorshift64(&generator)};
        qbl_inspection_u64 assembly_output;
        qbl_inspection_u64 reference_output;
        const uint32_t assembly_status =
            qbl_inspect_u64(&state, &assembly_output);
        const uint32_t reference_status =
            qbl_reference_inspect_u64(&state, &reference_output);
        CHECK(assembly_status == reference_status,
              "generated status mismatch at case %" PRIu64, i);
        CHECK(assembly_status != QBL_STATUS_OK ||
                  inspection_equal(&assembly_output, &reference_output),
              "generated output mismatch at case %" PRIu64, i);
    }
    printf("deterministic generated CP2 cases: %" PRIu64 "\n", cases);
    return 0;
}

int main(void) {
    CHECK(test_cp2_abi_probe() == 0, "CP2 ABI probe failed");
    CHECK(test_failure_atomicity() == 0, "CP2 failure atomicity failed");
    CHECK(test_first_domain_inspection_trace() == 0,
          "first-domain inspection trace failed");
    CHECK(test_phase_is_carried_but_not_a_selector() == 0,
          "phase-selection separation failed");
    CHECK(test_terminal_crossing_negative_control() == 0,
          "terminal crossing negative control failed");
    CHECK(test_u128_capacity_boundaries() == 0,
          "u128 capacity boundary tests failed");
    CHECK(test_exhaustive_reference_equivalence() == 0,
          "exhaustive CP2 differential failed");
    CHECK(test_deterministic_generated_equivalence() == 0,
          "generated CP2 differential failed");
    puts("PASS CP2 primitive admission inspection");
    return 0;
}
