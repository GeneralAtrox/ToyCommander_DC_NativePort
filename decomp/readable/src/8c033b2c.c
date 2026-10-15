#include "game.h"

/* Posts an event for an entity (entity_id is 1-based). The event takes a free record from the world's event
 * pool and is pushed onto the front of the posted list. Returns 1 when posted, 0 otherwise. */
s32 EntityEvent_Post(s32 key, s32 entity_id, s32 data, s32 kind)
{
    GameWorld *world;
    Entity *entity;
    u8 *record;
    u32 free_head;
    s32 remaining;
    u32 serial;

    if (entity_id == 0) {
        return 0;
    }

    world = g_world;
    if (*(u32 *)((u8 *)world + 0x138) == *(u32 *)((u8 *)world + 0x13c)) {
        return 0;
    }

    entity = world->entities[entity_id - 1];
    *(u32 *)((u8 *)entity + 0x38c) += 1u;

    free_head = *(u32 *)((u8 *)world + 0x134);
    if (free_head != 0) {
        record = (u8 *)(uintptr_t)free_head;
        *(u32 *)((u8 *)world + 0x134) = 0;
    } else {
        record = (u8 *)(uintptr_t)*(u32 *)((u8 *)world + 0x12c);
        remaining = (s32)*(u32 *)((u8 *)world + 0x138);
        while (remaining > 0 && *(u32 *)(record + 4) != 0) {
            remaining -= 1;
            record += 28;
        }
    }

    /* A record with kind 0 is free, so the stored kind is kind + 1. */
    serial = *(u32 *)((u8 *)world + 0x140);
    *(u32 *)((u8 *)world + 0x140) = serial + 1u;
    *(u32 *)record = serial;
    *(u32 *)(record + 4) = (u32)kind + 1u;
    *(u32 *)(record + 0xc) = 0;
    *(u32 *)(record + 0x10) = (u32)key;
    *(u32 *)(record + 0x14) = (u32)entity_id;
    *(u32 *)(record + 0x18) = (u32)data;
    *(u32 *)(record + 8) = *(u32 *)((u8 *)world + 0x130);
    *(u32 *)((u8 *)world + 0x130) = (u32)(uintptr_t)record;
    *(u32 *)((u8 *)world + 0x13c) += 1u;
    return 1;
}
