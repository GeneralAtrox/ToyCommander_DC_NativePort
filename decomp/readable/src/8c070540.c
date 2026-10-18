#include "game.h"

/* Pushes one textured strip vertex into g_clipTexStrip (the last three vertices), flushes the strip so far, and
 * emits the vertex when the strip is complete. Then selects the vertex function for the next vertices. */
void Lib_ClipStripTexClipped(const f32 *pos4, const f32 *uv, const f32 *baseRgb, const f32 *offsetRgb, f32 alpha)
{
    const LibClipPos *vertex = (const LibClipPos *)pos4;
    u32 oldMask;
    u32 newMask;
    s32 flushResult;
    LibClipPos *posSlot;
    LibClipTexAttr *attr;
    u32 i;

    oldMask = g_clipTexStrip.behind_mask;
    newMask = oldMask >> 1;
    /* Tested on the bits: a negative inv_w (sign bit set) means the vertex is behind the near plane. */
    if (*(const s32 *)&vertex->inv_w < 0) {
        newMask |= LIB_CLIP_BEHIND_NEWEST;
    }
    g_clipTexStrip.behind_mask = newMask;

    /* The flush advances the TA write pointer (r14), so it is read again after the call, never kept. */
    flushResult = Lib_ClipStripTexFlush(oldMask, 0, alpha);

    g_clipTexStrip.parity ^= 1u;

    /* The oldest slot takes the new vertex and becomes the newest; the other two move down one slot. */
    posSlot = g_clipTexStrip.pos[0];
    *posSlot = *vertex;
    g_clipTexStrip.pos[0] = g_clipTexStrip.pos[1];
    g_clipTexStrip.pos[1] = g_clipTexStrip.pos[2];
    g_clipTexStrip.pos[2] = posSlot;

    attr = g_clipTexStrip.attrs[0];
    g_clipTexStrip.attrs[0] = g_clipTexStrip.attrs[1];
    g_clipTexStrip.attrs[1] = g_clipTexStrip.attrs[2];
    g_clipTexStrip.attrs[2] = attr;

    for (i = 0; i < 3; i++) {
        attr->offset_rgb[i] = offsetRgb[i];
    }
    for (i = 0; i < 3; i++) {
        attr->base_rgb[i] = baseRgb[i];
    }
    attr->uv[0] = uv[0];
    attr->uv[1] = uv[1];
    attr->alpha = alpha;

    if (flushResult == 0) {
        if (g_clipTexStrip.behind_mask == 0u) {
            Lib_VtxEmitTexF(posSlot, attr, alpha);
            g_clipVertexTexFn = Lib_ClipStripTexInside;
        }
    } else {
        /* Mark the strip end in the vertex word two vertices back from the TA write pointer. */
        *(u32 *)(uintptr_t)(sh4_r(14) - 2u * PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
        if (g_clipTexStrip.behind_mask == LIB_CLIP_BEHIND_ALL) {
            g_clipVertexTexFn = Lib_ClipStripTexVertex3;
        }
    }
}
