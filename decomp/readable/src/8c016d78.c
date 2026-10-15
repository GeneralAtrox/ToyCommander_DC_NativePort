#include "game.h"

/* Empties pool A of the current world: nothing in use, and every item marked free and unlinked. */
void World_ResetPoolA(void)
{
    WorldMemory *mem;
    WorldPool *pool;
    WorldItemA *item;
    s32 count;

    mem = WORLD_MEMORY(g_world);
    pool = &mem->pool_a;
    pool->used = 0;
    mem->pool_a_extra = 0;
    pool->active = NULL;
    pool->free_hint = pool->items;
    item = (WorldItemA *)pool->items;
    for (count = pool->capacity; count > 0; count--) {
        item->flags = 0;
        item->next = NULL;
        item++;
    }
}
