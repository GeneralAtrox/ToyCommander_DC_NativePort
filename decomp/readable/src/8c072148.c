#include "game.h"

/* Emits the TA vertex where the edge from point `in` (the inside end) to point `out` (x holds the depth,
 * the out end's y and z are still divided by it) crosses the near plane: the position is lerped at the
 * crossing and projected with 1 / nearZ, the texture attributes are lerped between attrIn and attrOut. */
void fn_8c072148(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const Vec3 *inside = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *outside = (const Vec3 *)(uintptr_t)param_2;
    const LibClipTexAttr *attrIn = (const LibClipTexAttr *)(uintptr_t)param_r5;
    const LibClipTexAttr *attrOut = (const LibClipTexAttr *)(uintptr_t)param_3;
    LibPvrVertexTexF *vertex = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    f32 nearZ;
    f32 invNearZ;
    f32 depthDelta;
    f32 t;
    f32 outDepth;
    f32 deltaY;
    f32 deltaZ;
    f32 y;

    depthDelta = inside->x - outside->x;
    invNearZ = g_invNearZ;
    nearZ = g_nearZ;
    if ((depthDelta < 0.0f ? -depthDelta : depthDelta) > 1e-6f) {
        t = (inside->x - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }

    *(f32 *)&vertex->pcw = nearZ;
    vertex->z = invNearZ;

    outDepth = outside->x;
    deltaY = outside->y * outDepth - inside->y;
    deltaZ = outside->z * outDepth - inside->z;
    y = inside->y + t * deltaY;
    vertex->x = y * invNearZ;
    vertex->y = (inside->z + t * deltaZ) * invNearZ;

    Lib_VtxLerpTexAttr(vertex, attrIn, attrOut, t);

    vertex->pcw = PVR_PCW_VERTEX;
    vertex->base_a = g_vtxAlpha;

    /* the vertex is two TA slots long */
    sh4_set_r(14, (u32)(uintptr_t)(vertex + 1));
}
