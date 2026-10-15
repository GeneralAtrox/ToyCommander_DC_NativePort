#include "game.h"

/* Fires a tracer: takes a free item from the world's tracer pool (the free hint if set, else the first free item)
 * and links it to the head of the in-use list. Returns 0; does nothing when the pool is full. */
s32 Tracer_Spawn(Entity *owner, s32 point, const WeaponSlot *slot)
{
    GameWorld *world;
    WorldPool *pool;
    WorldItemC *items;
    WorldItemC *tracer;
    s32 i;

    world = g_world;
    pool = &world->mem.pool_c;
    if (pool->capacity == pool->used) {
        return 0;
    }

    items = (WorldItemC *)pool->items;
    if (pool->free_hint != NULL) {
        tracer = (WorldItemC *)pool->free_hint;
        pool->free_hint = NULL;
    } else {
        for (i = 0; i < pool->capacity; i++) {
            if (items[i].flags == 0) {
                break;
            }
        }
        tracer = &items[i];
    }

    tracer->next = (WorldItemC *)pool->active;
    pool->active = tracer;

    tracer->flags = 1u;
    *(Entity **)((u8 *)tracer + 0x04) = owner;
    *(s32 *)((u8 *)tracer + 0x08) = point;
    tracer->arg_0c = (s32)(uintptr_t)slot->enabled;
    tracer->arg_10 = slot->level;

    pool->used = pool->used + 1;
    return 0;
}
