#include "game.h"

/* Classifies the screen-space triangle (v0, v1, v2) by the sign of its cross product.
   Returns LIB_TRI_SKIP when all three x or all three y values are negative, or when the
   cross product lies within the cull epsilon. Otherwise returns LIB_TRI_FRONT or
   LIB_TRI_BACK, with the two swapped when flip is set. */
s32 Lib_MeshTriTest0(s32 flip, const f32 *v0, const f32 *v1, const f32 *v2)
{
    const u32 *bits0 = (const u32 *)v0;
    const u32 *bits1 = (const u32 *)v1;
    const u32 *bits2 = (const u32 *)v2;
    u32 xSignAll;
    u32 ySignAll;
    f32 x0;
    f32 x1;
    f32 x2;
    f32 y0;
    f32 y1;
    f32 y2;
    f32 leftTerm;
    f32 rightTerm;
    f32 cross;
    f32 eps;
    f32 negEps;

    /* The sign bit of an AND of words is set only when every word has it set. */
    xSignAll = bits0[1] & bits1[1] & bits2[1];
    ySignAll = bits0[2] & bits1[2] & bits2[2];
    if (((xSignAll | ySignAll) & 0x80000000u) != 0u) {
        return LIB_TRI_SKIP;
    }

    x0 = v0[1];
    x1 = v1[1];
    x2 = v2[1];
    y0 = v0[2];
    y1 = v1[2];
    y2 = v2[2];

    leftTerm = (x1 - x0) * (y2 - y0);
    rightTerm = (y1 - y0) * (x2 - x0);
    cross = leftTerm - rightTerm;

    eps = g_meshCullEpsilon;
    negEps = -eps;

    if (flip != 0) {
        if (cross > eps) {
            return LIB_TRI_BACK;
        }
        if (negEps > cross) {
            return LIB_TRI_FRONT;
        }
        return LIB_TRI_SKIP;
    }

    if (cross > eps) {
        return LIB_TRI_FRONT;
    }
    if (negEps > cross) {
        return LIB_TRI_BACK;
    }
    return LIB_TRI_SKIP;
}
