#include "game.h"

/* Mesh by 1-based id. Ids with RES_SHARED_ID set are looked up in the shared world. */
Mesh *World_GetMesh(s32 mesh_id)
{
    u32 index = (u32)mesh_id - 1u;
    GameWorld *world;

    if ((index & RES_SHARED_ID) != 0) {
        index &= ~RES_SHARED_ID;
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }
    return world->meshes[index];
}
