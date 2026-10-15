#include "game.h"

/* Returns the material with the given id (1-based). Ids with RES_SHARED_ID set are looked up in the shared
 * world; the others in the current level world. */
Material *World_GetMaterial(s32 material_id)
{
    u32 index;
    GameWorld *world;
    Material *materials;

    index = (u32)material_id - 1u;
    if ((index & RES_SHARED_ID) == 0) {
        world = &g_levelWorld;
    } else {
        world = &g_sharedWorld;
        index = index & ~RES_SHARED_ID;
    }
    /* GameWorld word 0x1d4: the material table (not declared in types.h yet). */
    materials = *(Material **)((u8 *)world + 0x1d4);
    return &materials[index];
}
