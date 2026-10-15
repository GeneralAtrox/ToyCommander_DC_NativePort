#include "game.h"

/* Allocates the item pool A of the current world: capacity free WorldItemA slots, none in use. Returns the pool
 * size in bytes, or 0 when the allocation fails. */
s32 World_InitPoolA(s32 capacity)
{
    WorldMemory *mem;
    WorldPool *pool;
    WorldItemA *item;
    u32 size;
    s32 i;

    size = sizeof(WorldItemA) * (u32)capacity;
    mem = WORLD_MEMORY(g_world);
    pool = &mem->pool_a;
    pool->items = Mem_AllocAligned(size);
    if (pool->items == NULL) {
        return 0;
    }
    pool->capacity = capacity;
    pool->used = 0;
    mem->pool_a_extra = 0;
    pool->active = NULL;
    pool->free_hint = pool->items;
    item = (WorldItemA *)pool->items;
    for (i = 0; i < capacity; i++) {
        item->flags = 0;
        item->next = NULL;
        item++;
    }
    return (s32)size;
}
