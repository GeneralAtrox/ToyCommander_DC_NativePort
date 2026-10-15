#include "game.h"

/* Sets up the current world's pool_c with capacity cleared WorldItemC items. Returns the array size in bytes,
 * or 0 if the allocation failed. */
s32 World_InitPoolC(s32 capacity)
{
    GameWorld *world;
    WorldPool *pool;
    WorldItemC *item;
    void *items;
    u32 size;
    s32 index;

    world = g_world;
    pool = &WORLD_MEMORY(world)->pool_c;
    size = (u32)capacity * 0x60u;

    items = Mem_AllocAligned(size);
    pool->items = items;
    if (items == NULL) {
        return 0;
    }

    pool->capacity = capacity;
    pool->used = 0;
    pool->active = NULL;
    pool->free_hint = items;

    item = (WorldItemC *)items;
    for (index = 0; index < capacity; index++) {
        item->flags = 0;
        item->next = NULL;
        item++;
    }

    JointPoses_Reset(0x1eu, (JointPose *)(uintptr_t)((s32)(uintptr_t)&g_itemCDraw));

    return (s32)size;
}
