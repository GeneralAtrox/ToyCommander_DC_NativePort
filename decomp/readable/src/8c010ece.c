#include "game.h"

/* Empties the current world's object pool: nothing is in use or linked, and every item's in-use flag and link are
 * cleared. */
void World_ResetObjects(void)
{
    WorldPool *pool = &WORLD_MEMORY(g_world)->objects;
    WorldObject *object;
    s32 count;
    s32 i;

    pool->used = 0;
    pool->active = 0;
    pool->free_hint = pool->items;

    object = (WorldObject *)pool->items;
    count = pool->capacity;
    for (i = 0; i < count; i++) {
        object->in_use = 0;
        object->next = 0;
        object++;
    }
}
