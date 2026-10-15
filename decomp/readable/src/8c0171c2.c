#include "game.h"

/* Stores the projectile pool's used count in *out_used and returns how many pool items are in use (flags set). */
s32 Projectiles_Count(s32 *out_used)
{
    WorldPool *pool;
    Projectile *items;
    s32 capacity;
    s32 count;
    s32 i;

    pool = PROJECTILE_POOL(g_world);
    *out_used = pool->used;

    items = (Projectile *)pool->items;
    capacity = pool->capacity;
    count = 0;
    for (i = 0; i < capacity; i++) {
        if (items[i].flags != 0) {
            count++;
        }
    }
    return count;
}
