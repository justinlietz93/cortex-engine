#include "qbl_abi.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(const char *program) {
    fprintf(stderr,
            "usage:\n"
            "  %s abi\n"
            "  %s b <u> <v>\n"
            "  %s corridor <steps>\n"
            "  %s inspect <domain> <k> <quarter_turns> <u> <v>\n"
            "  %s first-domain-inspect\n"
            "  %s step <domain> <k> <quarter_turns> <u> <v>\n"
            "  %s trace <transitions>\n"
            "  %s record-trace <transitions>\n"
            "  %s orthad-trace <transitions>\n",
            program, program, program, program, program, program, program,
            program, program);
}

static int parse_u64(const char *text, uint64_t *out) {
    errno = 0;
    char *end = NULL;
    const unsigned long long value = strtoull(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return 0;
    }
    *out = (uint64_t)value;
    return 1;
}

static const char *status_name(uint32_t status) {
    switch (status) {
    case QBL_STATUS_OK:
        return "OK";
    case QBL_STATUS_NULL:
        return "NULL";
    case QBL_STATUS_INVALID_PAIR:
        return "INVALID_PAIR";
    case QBL_STATUS_OVERFLOW:
        return "OVERFLOW";
    case QBL_STATUS_INVALID_STATE:
        return "INVALID_STATE";
    case QBL_STATUS_DOMAIN_RANGE:
        return "DOMAIN_RANGE";
    case QBL_STATUS_NEEDS_WIDE_PAIR:
        return "NEEDS_WIDE_PAIR";
    case QBL_STATUS_WORD_FULL:
        return "WORD_FULL";
    case QBL_STATUS_INVALID_WORD:
        return "INVALID_WORD";
    case QBL_STATUS_ORTHAD_FULL:
        return "ORTHAD_FULL";
    case QBL_STATUS_INVALID_ORTHAD:
        return "INVALID_ORTHAD";
    default:
        return "UNKNOWN";
    }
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

static const char *reason_name(uint32_t reason) {
    switch (reason) {
    case QBL_REASON_B_NEXT_WITHIN_CAPACITY:
        return "B_NEXT_WITHIN_CAPACITY";
    case QBL_REASON_B_FINAL_CROSSING:
        return "B_FINAL_CROSSING";
    case QBL_REASON_Q_B_BLOCKED_POSITION_AVAILABLE:
        return "Q_B_BLOCKED_POSITION_AVAILABLE";
    case QBL_REASON_L_DOMAIN_SATURATED:
        return "L_DOMAIN_SATURATED";
    default:
        return "NONE";
    }
}

static void print_product(const char *name, uint64_t hi, uint64_t lo) {
    if (hi == 0) {
        printf("%s=%" PRIu64 "\n", name, lo);
    } else {
        printf("%s_hi=0x%016" PRIx64 " %s_lo=0x%016" PRIx64 "\n",
               name, hi, name, lo);
    }
}

static int inspect_and_print(const qbl_inspect_state_u64 *state) {
    qbl_inspection_u64 inspection;
    memset(&inspection, 0, sizeof(inspection));
    const uint32_t status = qbl_inspect_u64(state, &inspection);
    printf("status=%s code=%" PRIu32 "\n", status_name(status), status);
    if (status != QBL_STATUS_OK) {
        return 1;
    }

    printf("next=%s reason=%s\n", primitive_name(inspection.primitive),
           reason_name(inspection.reason));
    printf("A=%" PRIu64 " k=%" PRIu64 " quarter_turns=%" PRIu64
           " u=%" PRIu64 " v=%" PRIu64 "\n",
           state->domain, state->local_position, state->quarter_turns,
           state->u, state->v);
    printf("N=%" PRIu64 " j=%" PRIu64 " capacity=2^%" PRIu64 "\n",
           inspection.phase_positions, inspection.global_position,
           inspection.capacity_exponent);
    printf("can_b=%" PRIu32 " can_q=%" PRIu32 " terminal=%" PRIu32
           "\n",
           inspection.can_b, inspection.can_q,
           inspection.terminal_position);
    if (inspection.next_u != 0 || inspection.next_v != 0) {
        printf("candidate=(%" PRIu64 ",%" PRIu64 ")\n",
               inspection.next_u, inspection.next_v);
    }
    print_product("current_product", inspection.current_product_hi,
                  inspection.current_product_lo);
    if (inspection.candidate_product_hi != 0 ||
        inspection.candidate_product_lo != 0) {
        print_product("candidate_product", inspection.candidate_product_hi,
                      inspection.candidate_product_lo);
    }
    return 0;
}


static void print_state(const char *label, const qbl_custody_state_u64 *state) {
    printf("%s A=%" PRIu64 " k=%" PRIu64 " quarter_turns=%" PRIu64
           " q=(%" PRIu64 ",%" PRIu64 ")\n",
           label, state->domain, state->local_position, state->quarter_turns,
           state->u, state->v);
}

static int step_and_print(qbl_custody_state_u64 *state) {
    const qbl_custody_state_u64 before = *state;
    qbl_transition_u64 transition;
    memset(&transition, 0, sizeof(transition));
    const uint32_t status = qbl_step_u64(state, &transition);
    printf("status=%s code=%" PRIu32 "\n", status_name(status), status);
    if (status != QBL_STATUS_OK) {
        return 1;
    }
    printf("primitive=%s reason=%s changed=%" PRIu32 "\n",
           primitive_name(transition.primitive), reason_name(transition.reason),
           transition.state_changed);
    print_state("before", &before);
    print_state("after ", state);
    printf("before_N=%" PRIu64 " before_j=%" PRIu64
           " before_capacity=2^%" PRIu64 "\n",
           transition.before_phase_positions,
           transition.before_global_position,
           transition.before_capacity_exponent);
    printf("after_N=%" PRIu64 " after_j=%" PRIu64
           " after_capacity=2^%" PRIu64 "\n",
           transition.after_phase_positions,
           transition.after_global_position,
           transition.after_capacity_exponent);
    print_product("before_product", transition.before_product_hi,
                  transition.before_product_lo);
    print_product("after_product", transition.after_product_hi,
                  transition.after_product_lo);
    return 0;
}

static int run_trace(uint64_t transitions) {
    qbl_custody_state_u64 state = {1, 1, 0, 0, 0};
    char word[4097];
    if (transitions > 4096) {
        fputs("trace is limited to 4096 transitions in the CP3 CLI\n", stderr);
        return 2;
    }

    print_state("start ", &state);
    for (uint64_t index = 0; index < transitions; ++index) {
        qbl_transition_u64 receipt;
        const uint32_t status = qbl_step_u64(&state, &receipt);
        if (status != QBL_STATUS_OK) {
            printf("transition=%" PRIu64 " status=%s code=%" PRIu32 "\n",
                   index + 1, status_name(status), status);
            return 1;
        }
        const char letter = receipt.primitive == QBL_PRIMITIVE_B ? 'B'
                            : receipt.primitive == QBL_PRIMITIVE_Q ? 'Q'
                                                                   : 'L';
        word[index] = letter;
        printf("transition=%" PRIu64 " primitive=%c A=%" PRIu64
               " k=%" PRIu64 " quarter_turns=%" PRIu64
               " q=(%" PRIu64 ",%" PRIu64 ") j=%" PRIu64 "\n",
               index + 1, letter, state.domain, state.local_position,
               state.quarter_turns, state.u, state.v,
               receipt.after_global_position);
    }
    word[transitions] = '\0';
    printf("word=%s\n", word);
    print_state("final ", &state);
    return 0;
}


static int run_record_trace(uint64_t transitions) {
    if (transitions > 4096) {
        fputs("record trace is limited to 4096 transitions in the CP4 CLI\n",
              stderr);
        return 2;
    }
    const size_t byte_count = (size_t)((transitions + UINT64_C(3)) >> 2);
    uint8_t *bytes = calloc(byte_count == 0 ? 1 : byte_count, 1);
    if (bytes == NULL) {
        fputs("allocation failed\n", stderr);
        return 1;
    }

    qbl_retained_state_u64 state = {
        1, 1, 0, 0, 0, bytes, transitions, 0,
    };
    qbl_transition_u64 receipt;
    for (uint64_t index = 0; index < transitions; ++index) {
        const uint32_t status = qbl_step_record_u64(&state, &receipt);
        if (status != QBL_STATUS_OK) {
            printf("transition=%" PRIu64 " status=%s code=%" PRIu32 "\n",
                   index + 1, status_name(status), status);
            free(bytes);
            return 1;
        }
    }

    char word[4097];
    for (uint64_t index = 0; index < transitions; ++index) {
        uint32_t primitive = 0;
        const uint32_t status =
            qbl_word_get_u2(bytes, state.word_length, index, &primitive);
        if (status != QBL_STATUS_OK) {
            fprintf(stderr, "decode failed at %" PRIu64 ": %s\n", index,
                    status_name(status));
            free(bytes);
            return 1;
        }
        word[index] = primitive == QBL_PRIMITIVE_B ? 'B'
                      : primitive == QBL_PRIMITIVE_Q ? 'Q'
                                                     : 'L';
    }
    word[transitions] = '\0';

    printf("word_length=%" PRIu64 "\n", state.word_length);
    printf("word=%s\n", word);
    fputs("packed_hex=", stdout);
    for (size_t i = 0; i < byte_count; ++i) {
        printf("%02x", bytes[i]);
    }
    fputc('\n', stdout);
    printf("final A=%" PRIu64 " k=%" PRIu64 " quarter_turns=%" PRIu64
           " q=(%" PRIu64 ",%" PRIu64 ")\n",
           state.domain, state.local_position, state.quarter_turns,
           state.u, state.v);
    free(bytes);
    return 0;
}

static void print_axis(uint64_t index, const qbl_orthad_axis_u128 *axis) {
    const char *kind = axis->flags == QBL_ORTHAD_AXIS_ACTIVE ? "active"
                       : axis->flags == QBL_ORTHAD_AXIS_LATCHED ? "latched"
                                                               : "invalid";
    printf("axis=%" PRIu64 " kind=%s phase=%" PRIu32
           " origin_hi=0x%016" PRIx64 " origin_lo=0x%016" PRIx64
           " current_hi=0x%016" PRIx64 " current_lo=0x%016" PRIx64 "\n",
           index, kind, axis->phase_quadrant,
           axis->origin_product_hi, axis->origin_product_lo,
           axis->current_product_hi, axis->current_product_lo);
}

static int run_orthad_trace(uint64_t transitions) {
    if (transitions > 4096) {
        fputs("orthad trace is limited to 4096 transitions in the CP5 CLI\n",
              stderr);
        return 2;
    }
    qbl_orthad_axis_u128 axes[64];
    memset(axes, 0, sizeof(axes));
    axes[0].origin_product_lo = 1;
    axes[0].current_product_lo = 1;
    axes[0].flags = QBL_ORTHAD_AXIS_ACTIVE;
    qbl_orthad_local_state_u64 state = {
        1, 1, 0, 0, 0, axes, 64, 1,
    };
    char word[4097];
    for (uint64_t index = 0; index < transitions; ++index) {
        qbl_transition_u64 receipt;
        memset(&receipt, 0, sizeof(receipt));
        const uint32_t status =
            qbl_step_orthad_local_u64(&state, &receipt);
        if (status != QBL_STATUS_OK) {
            printf("transition=%" PRIu64 " status=%s code=%" PRIu32 "\n",
                   index + 1, status_name(status), status);
            return 1;
        }
        word[index] = receipt.primitive == QBL_PRIMITIVE_B ? 'B'
                      : receipt.primitive == QBL_PRIMITIVE_Q ? 'Q'
                                                             : 'L';
        /* Receipt is observation only. It is not used by the next step. */
        memset(&receipt, 0xA5, sizeof(receipt));
    }
    word[transitions] = '\0';
    printf("observed_prefix=%s\n", word);
    printf("final A=%" PRIu64 " k=%" PRIu64 " quarter_turns=%" PRIu64
           " q=(%" PRIu64 ",%" PRIu64 ") axis_count=%" PRIu64 "\n",
           state.domain, state.local_position, state.quarter_turns,
           state.u, state.v, state.axis_count);
    for (uint64_t i = 0; i < state.axis_count; ++i) {
        print_axis(i, &axes[i]);
    }
    return 0;
}

static int print_first_domain_inspection(void) {
    static const qbl_inspect_state_u64 states[] = {
        {1, 1, 0, 0, 0},   {1, 2, 0, 0, 0},   {1, 2, 0, 1, 1},
        {1, 2, 0, 2, 2},   {2, 3, 0, 2, 2},   {3, 5, 0, 2, 2},
        {5, 8, 0, 2, 2},   {5, 8, 0, 3, 3},   {8, 13, 0, 3, 3},
        {8, 13, 0, 4, 4},  {13, 21, 0, 4, 4}, {21, 34, 0, 4, 4},
        {21, 34, 0, 5, 5}, {34, 55, 0, 5, 5}, {55, 89, 0, 5, 5},
        {55, 89, 1, 0, 5},
    };
    char word[sizeof(states) / sizeof(states[0]) + 1];

    for (size_t i = 0; i < sizeof(states) / sizeof(states[0]); ++i) {
        qbl_inspection_u64 inspection;
        const uint32_t status = qbl_inspect_u64(&states[i], &inspection);
        if (status != QBL_STATUS_OK) {
            fprintf(stderr, "inspection %zu failed: %s\n", i,
                    status_name(status));
            return 1;
        }
        const char letter = inspection.primitive == QBL_PRIMITIVE_B ? 'B'
                            : inspection.primitive == QBL_PRIMITIVE_Q ? 'Q'
                                                                     : 'L';
        word[i] = letter;
        printf("index=%zu A=%" PRIu64 " k=%" PRIu64 " q=(%" PRIu64
               ",%" PRIu64 ") j=%" PRIu64 " capacity=2^%" PRIu64
               " next=%c reason=%s\n",
               i, states[i].domain, states[i].local_position, states[i].u,
               states[i].v, inspection.global_position,
               inspection.capacity_exponent, letter,
               reason_name(inspection.reason));
    }
    word[sizeof(states) / sizeof(states[0])] = '\0';
    printf("word=%s\n", word);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        usage(argv[0]);
        return 2;
    }

    if (strcmp(argv[1], "abi") == 0 && argc == 2) {
        printf("abi_version=0x%08" PRIx32 "\n", qbl_kernel_abi_version());
        printf("pair_size=%" PRIu32 " pair_align=%" PRIu32 "\n",
               qbl_kernel_pair_size(), qbl_kernel_pair_align());
        printf("inspect_state_size=%" PRIu32
               " inspect_state_align=%" PRIu32 "\n",
               qbl_kernel_inspect_state_size(),
               qbl_kernel_inspect_state_align());
        printf("inspection_size=%" PRIu32 " inspection_align=%" PRIu32
               "\n",
               qbl_kernel_inspection_size(), qbl_kernel_inspection_align());
        printf("transition_size=%" PRIu32 " transition_align=%" PRIu32
               "\n",
               qbl_kernel_transition_size(), qbl_kernel_transition_align());
        printf("retained_state_size=%" PRIu32
               " retained_state_align=%" PRIu32 "\n",
               qbl_kernel_retained_state_size(),
               qbl_kernel_retained_state_align());
        printf("orthad_axis_size=%" PRIu32 " orthad_axis_align=%" PRIu32 "\n",
               qbl_kernel_orthad_axis_size(), qbl_kernel_orthad_axis_align());
        printf("orthad_state_size=%" PRIu32 " orthad_state_align=%" PRIu32 "\n",
               qbl_kernel_orthad_local_state_size(),
               qbl_kernel_orthad_local_state_align());
        return 0;
    }

    if (strcmp(argv[1], "b") == 0 && argc == 4) {
        qbl_pair_u64 pair = {0, 0};
        if (!parse_u64(argv[2], &pair.u) || !parse_u64(argv[3], &pair.v)) {
            fputs("invalid unsigned integer\n", stderr);
            return 2;
        }
        const uint32_t status = qbl_b_u64(&pair);
        printf("status=%s code=%" PRIu32 " u=%" PRIu64 " v=%" PRIu64
               "\n",
               status_name(status), status, pair.u, pair.v);
        return status == QBL_STATUS_OK ? 0 : 1;
    }

    if (strcmp(argv[1], "corridor") == 0 && argc == 3) {
        uint64_t steps = 0;
        if (!parse_u64(argv[2], &steps)) {
            fputs("invalid step count\n", stderr);
            return 2;
        }

        qbl_pair_u64 pair = {1, 1};
        printf("step=0 u=1 v=1 product=1\n");
        for (uint64_t step = 1; step <= steps; ++step) {
            const uint32_t status = qbl_b_u64(&pair);
            if (status != QBL_STATUS_OK) {
                printf("step=%" PRIu64 " status=%s code=%" PRIu32
                       " u=%" PRIu64 " v=%" PRIu64 "\n",
                       step, status_name(status), status, pair.u, pair.v);
                return 1;
            }
            const __uint128_t product = (__uint128_t)pair.u * pair.v;
            if (product <= UINT64_MAX) {
                printf("step=%" PRIu64 " u=%" PRIu64 " v=%" PRIu64
                       " product=%" PRIu64 "\n",
                       step, pair.u, pair.v, (uint64_t)product);
            } else {
                printf("step=%" PRIu64 " u=%" PRIu64 " v=%" PRIu64
                       " product=OVERFLOW_U64\n",
                       step, pair.u, pair.v);
            }
        }
        return 0;
    }

    if (strcmp(argv[1], "inspect") == 0 && argc == 7) {
        qbl_inspect_state_u64 state;
        if (!parse_u64(argv[2], &state.domain) ||
            !parse_u64(argv[3], &state.local_position) ||
            !parse_u64(argv[4], &state.quarter_turns) ||
            !parse_u64(argv[5], &state.u) ||
            !parse_u64(argv[6], &state.v)) {
            fputs("invalid unsigned integer\n", stderr);
            return 2;
        }
        return inspect_and_print(&state);
    }


    if (strcmp(argv[1], "step") == 0 && argc == 7) {
        qbl_custody_state_u64 state;
        if (!parse_u64(argv[2], &state.domain) ||
            !parse_u64(argv[3], &state.local_position) ||
            !parse_u64(argv[4], &state.quarter_turns) ||
            !parse_u64(argv[5], &state.u) ||
            !parse_u64(argv[6], &state.v)) {
            fputs("invalid unsigned integer\n", stderr);
            return 2;
        }
        return step_and_print(&state);
    }

    if (strcmp(argv[1], "trace") == 0 && argc == 3) {
        uint64_t transitions = 0;
        if (!parse_u64(argv[2], &transitions)) {
            fputs("invalid transition count\n", stderr);
            return 2;
        }
        return run_trace(transitions);
    }

    if (strcmp(argv[1], "record-trace") == 0 && argc == 3) {
        uint64_t transitions = 0;
        if (!parse_u64(argv[2], &transitions)) {
            fputs("invalid transition count\n", stderr);
            return 2;
        }
        return run_record_trace(transitions);
    }

    if (strcmp(argv[1], "orthad-trace") == 0 && argc == 3) {
        uint64_t transitions = 0;
        if (!parse_u64(argv[2], &transitions)) {
            fputs("invalid transition count\n", stderr);
            return 2;
        }
        return run_orthad_trace(transitions);
    }

    if (strcmp(argv[1], "first-domain-inspect") == 0 && argc == 2) {
        return print_first_domain_inspection();
    }

    usage(argv[0]);
    return 2;
}
