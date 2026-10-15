#include "game.h"

/* Looks up a mesh by its 1-based id. Ids with bit 30 set are in the shared world, the rest in the level world.
 * The mesh table pointer is at GameWorld + 0x1d8 (no GameWorld field for it yet). */
Mesh *World_GetMesh(s32 mesh_id)
{
    GameWorld *world;
    Mesh **meshes;
    u32 index;

    index = (u32)mesh_id - 1u;
    if ((index & 0x40000000u) != 0) {
        index = index & 0xbfffffffu;
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }
    meshes = *(Mesh ***)((u8 *)world + 0x1d8);
    return meshes[index];
}
