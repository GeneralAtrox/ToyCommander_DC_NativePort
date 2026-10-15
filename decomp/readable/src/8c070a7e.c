#include "game.h"

/* Runs the screen-space facing test on a triangle, stores the result in g_meshGroupState, and returns 0. */
s32 Lib_MeshTriTest2Store(s32 flip, const f32 *a, const f32 *b, const f32 *c)
{
    s32 facing;

    facing = Lib_MeshTriTest2(flip, a, b, c);
    g_meshGroupState = (u32)facing;
    return 0;
}
