#include "game.h"

/* The animation with the given id (ids count from 1). Ids with RES_SHARED_ID set come from the shared world's
 * table; all others from the level world's. */
void *World_GetAnim(s32 anim_id)
{
    u32 index = (u32)anim_id - 1u;
    GameWorld *world;
    void **anims;

    if ((index & RES_SHARED_ID) != 0) {
        index = index & ~RES_SHARED_ID;
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }

    anims = WORLD_ANIMS(world);
    return anims[index];
}
