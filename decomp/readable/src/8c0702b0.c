#include "game.h"

/* Emits the vertex where a strip edge from a to b crosses the near plane: its position is the cut point
 * projected with the near-plane inverse, its attributes are lerped from attrA and attrB, and the vertex
 * is closed with the strip's sprite parameter. */
void Lib_ClipStripTexEmitNear(const LibClipPos *a, const LibClipTexAttr *attrA, const LibClipPos *b, const LibClipTexAttr *attrB)
{
    LibPvrVertexTexF *out;
    LibClipPos *clip;
    f32 nearZ;
    f32 invNearZ;
    f32 depthDelta;
    f32 absDepthDelta;
    f32 cut;
    f32 bX;
    f32 bY;
    f32 bDepth;
    f32 xDelta;
    f32 yDelta;
    f32 xLerp;
    f32 yLerp;

    out = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    clip = (LibClipPos *)out;

    nearZ = g_nearZ;
    invNearZ = g_invNearZ;

    depthDelta = a->depth - b->depth;
    absDepthDelta = depthDelta;
    if (absDepthDelta < 0.0f) {
        absDepthDelta = -absDepthDelta;
    }
    if (absDepthDelta > 1e-06f) {
        cut = (a->depth - nearZ) / depthDelta;
    } else {
        cut = 1.0f;
    }

    clip->depth = nearZ;
    clip->inv_w = invNearZ;

    bX = b->x;
    bY = b->y;
    bDepth = b->depth;

    xDelta = bX * bDepth - a->x;
    xLerp = a->x + cut * xDelta;
    clip->x = xLerp * invNearZ;

    yDelta = bY * bDepth - a->y;
    yLerp = a->y + cut * yDelta;
    clip->y = yLerp * invNearZ;

    Lib_VtxLerpTexAttrAlpha(out, attrA, attrB, cut);

    out->pcw = PVR_PCW_VERTEX;
    out->base_a = g_spriteParamB;
    sh4_set_r(14, (u32)(uintptr_t)(out + 1));
}
