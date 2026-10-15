#include "game.h"

/* Returns the sound description for an id (ids count from 1). Ids with RES_SHARED_ID are looked up in the
 * shared world's table, all others in the level world's. */
const SoundDef *World_GetSoundDef(s32 sound_id)
{
    const GameWorld *world;
    u32 index;

    index = (u32)sound_id - 1u;
    if ((index & RES_SHARED_ID) != 0) {
        index = index & ~RES_SHARED_ID;
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }
    return world->sound_defs[index];
}
