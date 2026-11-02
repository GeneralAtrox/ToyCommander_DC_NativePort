#include "game.h"

static f32 abs_f32(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Emits the vertex where a colour strip edge crosses the near plane: the position cut at g_nearZ into the
 * vertex at r14, the colour interpolated by Lib_VtxLerpPos, then the vertex command word and g_vtxAlpha. */
void Lib_ClipStripColorCrossNear(const LibClipPos *startPos, const LibClipColor *startColor, const LibClipPos *endPos, const LibClipColor *endColor)
{
    u32 savedR13 = sh4_r(13);
    LibClipPos *vertex = (LibClipPos *)(uintptr_t)sh4_r(14);
    f32 nearZ;
    f32 invNearZ;
    f32 depthDelta;
    f32 t;
    f32 dx;
    f32 dy;
    u32 *command;

    depthDelta = startPos->depth - endPos->depth;
    invNearZ = g_invNearZ;
    nearZ = g_nearZ;
    if (abs_f32(depthDelta) > 1e-06f) {
        t = (startPos->depth - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }
    vertex->depth = nearZ;
    vertex->inv_w = invNearZ;

    dx = endPos->x * endPos->depth - startPos->x;
    dy = endPos->y * endPos->depth - startPos->y;
    vertex->x = sh4_fmac(t, dx, startPos->x) * invNearZ;
    vertex->y = sh4_fmac(t, dy, startPos->y) * invNearZ;

    sh4_set_r(13, (u32)(uintptr_t)vertex);
    Lib_VtxLerpPos((s32)(uintptr_t)vertex, (u32)(uintptr_t)startColor, (u32)(uintptr_t)endColor, t);

    command = (u32 *)(uintptr_t)sh4_r(14);
    command[0] = 0xe0000000u;
    *(f32 *)(command + 4) = g_vtxAlpha;
    sh4_set_r(13, savedR13);
    sh4_set_r(14, (u32)(uintptr_t)(command + 8));
}
