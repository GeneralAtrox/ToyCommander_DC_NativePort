#include "game.h"

/* The effect with the given 1-based id. Ids with RES_SHARED_ID set are looked up in the shared world. */
const EffectDef *World_GetEffectDef(s32 effect_id)
{
    u32 index = (u32)effect_id - 1u;
    GameWorld *world;
    const EffectDef **defs;

    if ((index & RES_SHARED_ID) != 0u) {
        world = &g_sharedWorld;
        index &= ~RES_SHARED_ID;
    } else {
        world = &g_levelWorld;
    }

    defs = world->effect_defs;
    return defs[index];
}
