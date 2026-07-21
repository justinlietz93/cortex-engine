#include "world_core_v0.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static wc_cause_v0 cause0(void) { return wc_external_input(0u, 0u, 0u); }

static uint64_t spawn_actor(wc_world_v0 *world, uint16_t health) {
    wc_cause_v0 cause = cause0();
    wc_intent_v0 intent = wc_spawn_actor(0u, health, 0u);
    wc_transition_result_v0 result = wc_world_transact(world, &cause, 1u, &intent, 1u);
    assert(result.status == WC_STATUS_OK);
    return world->object_key[0];
}

int main(void) {
    wc_world_v0 world;
    wc_world_v0 before;
    wc_transition_result_v0 result;
    wc_cause_v0 cause = cause0();

    wc_world_init(&world, 0u);
    before = world;
    result = wc_world_transact(&world, NULL, 0u, NULL, 0u);
    assert(result.status == WC_STATUS_NO_WORK);
    assert(memcmp(&world, &before, sizeof(world)) == 0);

    {
        wc_world_v0 a, b;
        wc_intent_v0 intents[2];
        wc_intent_v0 reversed[2];
        wc_world_init(&a, 0u);
        wc_world_init(&b, 0u);
        intents[0] = wc_spawn_actor(0u, 100u, 0u);
        intents[1] = wc_spawn_item(1u, 7u, 2u, 1u);
        reversed[0] = intents[1];
        reversed[1] = intents[0];
        assert(wc_world_transact(&a, &cause, 1u, intents, 2u).status == WC_STATUS_OK);
        assert(wc_world_transact(&b, &cause, 1u, reversed, 2u).status == WC_STATUS_OK);
        assert(memcmp(&a, &b, sizeof(a)) == 0);
        assert(a.object_key[0] == 1u && a.object_key[1] == 2u);
    }

    wc_world_init(&world, 0u);
    {
        uint64_t key = spawn_actor(&world, 100u);
        wc_handle_v0 old_handle = wc_world_handle(&world, key);
        wc_intent_v0 despawn = wc_despawn(0u, key);
        uint64_t key_out = 0u;
        assert(wc_world_transact(&world, &cause, 1u, &despawn, 1u).status == WC_STATUS_OK);
        assert(wc_world_validate_handle(&world, old_handle, &key_out) == 0);
        {
            wc_intent_v0 spawn = wc_spawn_actor(0u, 50u, 0u);
            wc_handle_v0 new_handle;
            assert(wc_world_transact(&world, &cause, 1u, &spawn, 1u).status == WC_STATUS_OK);
            new_handle = wc_world_handle(&world, world.object_key[0]);
            assert(new_handle.slot == old_handle.slot);
            assert(new_handle.generation != old_handle.generation);
        }
    }

    wc_world_init(&world, 0u);
    {
        uint64_t key = spawn_actor(&world, 100u);
        wc_intent_v0 intents[2];
        intents[0] = wc_replace_kinematics(0u, key, 1, 2, 3, 4, 5, 6);
        intents[1] = wc_replace_kinematics(1u, key, 7, 8, 9, 10, 11, 12);
        before = world;
        result = wc_world_transact(&world, &cause, 1u, intents, 2u);
        assert(result.status == WC_STATUS_FAULT);
        assert(result.fault == WC_FAULT_EXCLUSIVE_CONFLICT);
        assert(memcmp(&world, &before, sizeof(world)) == 0);
    }

    {
        wc_world_v0 a, b;
        wc_intent_v0 first[2], second[2];
        uint64_t key_a, key_b;
        wc_world_init(&a, 0u);
        wc_world_init(&b, 0u);
        key_a = spawn_actor(&a, 10u);
        key_b = spawn_actor(&b, 10u);
        first[0] = wc_apply_health_delta(0u, key_a, 70000);
        first[1] = wc_apply_health_delta(1u, key_a, -70000);
        second[0] = wc_apply_health_delta(1u, key_b, -70000);
        second[1] = wc_apply_health_delta(0u, key_b, 70000);
        assert(wc_world_transact(&a, &cause, 1u, first, 2u).status == WC_STATUS_OK);
        assert(wc_world_transact(&b, &cause, 1u, second, 2u).status == WC_STATUS_OK);
        assert(a.actor_health[0] == 10u && b.actor_health[0] == 10u);
        assert(memcmp(&a, &b, sizeof(a)) == 0);
    }

    wc_world_init(&world, 0u);
    {
        size_t i;
        for (i = 0; i < WC_CP7_OBJECT_CAPACITY; ++i) {
            wc_intent_v0 spawn = wc_spawn_actor(0u, 1u, 0u);
            assert(wc_world_transact(&world, &cause, 1u, &spawn, 1u).status == WC_STATUS_OK);
        }
        {
            uint64_t next_key = world.next_object_key;
            wc_intent_v0 spawn = wc_spawn_actor(0u, 1u, 0u);
            result = wc_world_transact(&world, &cause, 1u, &spawn, 1u);
            assert(result.status == WC_STATUS_OK);
            assert(result.rejected_requests == 1u);
            assert(world.next_object_key == next_key);
        }
    }

    wc_world_init(&world, 0u);
    before = world;
    {
        wc_intent_v0 spawn = wc_spawn_actor(0u, 1u, 0u);
        result = wc_world_transact(&world, NULL, 0u, &spawn, 1u);
        assert(result.status == WC_STATUS_FAULT);
        assert(result.fault == WC_FAULT_CAUSE_MISSING);
        assert(memcmp(&world, &before, sizeof(world)) == 0);
    }

    assert(wc_xi_port_status() == WC_XI_NOT_DERIVED);

    printf("CP7 canonical cause ordering: PASS\n");
    printf("CP7 fixed-capacity SoA identity and generation: PASS\n");
    printf("CP7 atomic validation/commit and no-work behavior: PASS\n");
    printf("CP7 additive wide fold and explicit rejection: PASS\n");
    printf("CP7 Xi world-admission port: NOT_DERIVED and inert\n");
    printf("PASS CP7 one-zone world-core skeleton\n");
    return 0;
}
