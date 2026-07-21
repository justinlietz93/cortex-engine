
#include "qbl_wide_v0.h"
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t used_limbs(const uint64_t *x, uint32_t count) {
    while (count > 0 && x[count - 1] == 0) count--;
    return count;
}

static long double product_log(const uint64_t *p) {
    uint32_t used = used_limbs(p, QBL_WIDE_MAX_PRODUCT_LIMBS);
    if (used == 0) return -INFINITY;
    long double mantissa = (long double)p[used - 1];
    if (used >= 2) mantissa += ldexpl((long double)p[used - 2], -64);
    if (used >= 3) mantissa += ldexpl((long double)p[used - 3], -128);
    return logl(mantissa) + (long double)(used - 1) * 64.0L * logl(2.0L);
}

static void print_hex_limbs(FILE *f, const uint64_t *x, uint32_t count) {
    int started = 0;
    for (int i = (int)count - 1; i >= 0; --i) {
        if (!started) {
            if (x[i] == 0 && i != 0) continue;
            fprintf(f, "%" PRIx64, x[i]);
            started = 1;
        } else {
            fprintf(f, "%016" PRIx64, x[i]);
        }
    }
}

int main(int argc, char **argv) {
    uint64_t target_domain = 5;
    if (argc > 1) target_domain = strtoull(argv[1], NULL, 10);

    qbl_wide_custody_v0 state = {0};
    state.u[0] = 1;
    state.v[0] = 1;
    qbl_wide_transition_v0 transition = {0};
    qbl_wide_limb_demand_v0 demand = {0};

    uint64_t tick = 0;
    uint64_t b_since_closure = 0;
    uint64_t q_in_domain = 0;
    uint64_t b_in_domain = 0;
    uint64_t domain_start_tick = 0;

    FILE *events = fopen("primitive_events.csv", "w");
    FILE *cells = fopen("q_cells.csv", "w");
    FILE *l_events = fopen("l_events.csv", "w");
    if (!events || !cells || !l_events) return 2;

    fprintf(events, "tick,primitive,reason,domain,local_position,quarter_turns,u_hex,v_hex,product_hex,burden_depth_ln\n");
    fprintf(cells, "tick,domain,cell_index,global_position,b_load_count,closure_duration,u_hex,v_hex,product_hex,burden_depth_ln,aperture_log_ln\n");
    fprintf(l_events, "tick,completed_domain,next_domain,q_cells,b_events,l_event,m_events,j_events,m_over_j,domain_ticks,u_hex,v_hex,product_hex,burden_depth_ln\n");

    while (state.domain < target_domain) {
        uint32_t status = qbl_step_wide_v0(&state, QBL_WIDE_MAX_PAIR_LIMBS, &transition, &demand);
        if (status != QBL_WIDE_STATUS_OK) {
            fprintf(stderr, "qbl_step_wide_v0 failed status=%u tick=%" PRIu64 " domain=%" PRIu64 " demand=%u\n", status, tick, state.domain, demand.required_pair_limbs);
            return 3;
        }
        tick++;
        char primitive = transition.primitive == QBL_WIDE_PRIMITIVE_B ? 'B' : transition.primitive == QBL_WIDE_PRIMITIVE_Q ? 'Q' : 'L';
        long double w = product_log(transition.after_product);

        fprintf(events, "%" PRIu64 ",%c,%u,%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",", tick, primitive, transition.reason, state.domain, state.local_position, state.quarter_turns);
        print_hex_limbs(events, state.u, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', events);
        print_hex_limbs(events, state.v, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', events);
        print_hex_limbs(events, transition.after_product, QBL_WIDE_MAX_PRODUCT_LIMBS);
        fprintf(events, ",%.21Lg\n", w);

        if (transition.primitive == QBL_WIDE_PRIMITIVE_B) {
            b_since_closure++;
            b_in_domain++;
        } else if (transition.primitive == QBL_WIDE_PRIMITIVE_Q) {
            q_in_domain++;
            fprintf(cells, "%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",", tick, state.domain, q_in_domain, transition.after_global_position, b_since_closure, b_since_closure + 1);
            print_hex_limbs(cells, state.u, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', cells);
            print_hex_limbs(cells, state.v, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', cells);
            print_hex_limbs(cells, transition.after_product, QBL_WIDE_MAX_PRODUCT_LIMBS);
            fprintf(cells, ",%.21Lg,%.21Lg\n", w, -w);
            b_since_closure = 0;
        } else {
            uint64_t completed_domain = state.domain - 1;
            uint64_t m_events = b_in_domain + 1;
            long double ratio = q_in_domain ? (long double)m_events / (long double)q_in_domain : 0.0L;
            fprintf(l_events, "%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",1,%" PRIu64 ",%" PRIu64 ",%.21Lg,%" PRIu64 ",", tick, completed_domain, state.domain, q_in_domain, b_in_domain, m_events, q_in_domain, ratio, tick - domain_start_tick);
            print_hex_limbs(l_events, state.u, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', l_events);
            print_hex_limbs(l_events, state.v, QBL_WIDE_MAX_PAIR_LIMBS); fputc(',', l_events);
            print_hex_limbs(l_events, transition.after_product, QBL_WIDE_MAX_PRODUCT_LIMBS);
            fprintf(l_events, ",%.21Lg\n", w);
            q_in_domain = 0;
            b_in_domain = 0;
            b_since_closure = 0;
            domain_start_tick = tick;
        }
    }

    fclose(events);
    fclose(cells);
    fclose(l_events);
    return 0;
}
