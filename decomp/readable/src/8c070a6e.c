#include "game.h"

/* Runs the mesh triangle facing test and stores its result in the mesh group state. */
s32 Lib_MeshTriTest1Store(s32 flip, s32 i0, s32 i1, s32 i2)
{
    s32 facing;

    facing = Lib_MeshTriTest1(flip, i0, i1, i2);
    g_meshGroupState = (u32)facing;

    return 0;
}
