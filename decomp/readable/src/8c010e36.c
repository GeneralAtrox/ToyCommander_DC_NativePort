#include "game.h"

/* Allocates the current world's object pool for capacity WorldObjects and empties it. Returns the pool size in
 * bytes, or 0 if the allocation failed. */
s32 World_InitObjects(s32 capacity)
{
    WorldPool *pool = &WORLD_MEMORY(g_world)->objects;
    u32 pool_size = (u32)capacity * (u32)sizeof(WorldObject);
    WorldObject *items = (WorldObject *)Mem_AllocAligned(pool_size);
    s32 i;

    pool->items = items;
    if (items == NULL) {
        return 0;
    }

    pool->capacity = capacity;
    pool->used = 0;
    pool->active = NULL;
    pool->free_hint = items;
    for (i = 0; i < capacity; i++) {
        items[i].in_use = 0u;
        items[i].next = NULL;
    }
    return (s32)pool_size;
}
