#include "game.h"

/* Runs the facing test on a triangle. Returns 1 when the test reports 2 (no result stored);
 * otherwise stores the test result in g_meshGroupState and returns 0. */
s32 Lib_MeshTriTest0Store(s32 flip, const f32 *v0, const f32 *v1, const f32 *v2)
{
    s32 result;

    result = Lib_MeshTriTest0(flip, v0, v1, v2);
    if (result == 2) {
        return 1;
    }

    g_meshGroupState = result;
    return 0;
}
