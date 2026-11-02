#include "game.h"

/* fabs on the bits. */
static f32 abs_f32(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Emits the vertex where the strip edge a-b crosses the near plane: the position is cut at g_nearZ (the colour
 * lerped by Lib_VtxLerpColorF), then the next vertex word with alpha g_vtxAlpha. */
void Lib_ClipStripColorEmitNear(const LibClipPos *a, const LibClipColor *colorA, const LibClipPos *b, const LibClipColor *colorB)
{
    LibPvrVertexColorF *vertex = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    LibPvrVertexColorF *next;
    f32 depthDelta = a->depth - b->depth;
    f32 invNearZ = g_invNearZ;
    f32 nearZ = g_nearZ;
    f32 t;
    f32 dx;
    f32 dy;

    if (abs_f32(depthDelta) > 1e-06f)
        t = (a->depth - nearZ) / depthDelta;
    else
        t = 1.0f;

    *(f32 *)&vertex->pcw = nearZ;
    vertex->z = invNearZ;
    dx = b->x * b->depth - a->x;
    dy = b->y * b->depth - a->y;
    vertex->x = sh4_fmac(t, dx, a->x) * invNearZ;
    vertex->y = sh4_fmac(t, dy, a->y) * invNearZ;

    Lib_VtxLerpColorF(vertex, colorA, colorB, t);

    next = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    next->pcw = PVR_PCW_VERTEX;
    next->a = g_vtxAlpha;
    sh4_set_r(14, (u32)(uintptr_t)(next + 1));
}
