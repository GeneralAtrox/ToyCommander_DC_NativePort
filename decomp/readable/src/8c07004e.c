#include "game.h"

/* Copies the new vertex's position into the oldest slot, then rotates the strip so that slot is the newest. */
static void clip_strip_store_pos(const f32 *pos4)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    LibClipPos *oldest = strip->pos[0];
    LibClipPos *previous = strip->pos[1];
    LibClipPos *newest = strip->pos[2];

    oldest->depth = pos4[0];
    oldest->x = pos4[1];
    oldest->y = pos4[2];
    oldest->inv_w = pos4[3];

    strip->pos[0] = previous;
    strip->pos[1] = newest;
    strip->pos[2] = oldest;
}

/* Same rotation for the colours, then the new vertex's rgb and alpha go into the newest slot. */
static void clip_strip_store_color(const f32 *rgb, f32 alpha)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    LibClipColor *oldest = strip->colors[0];
    LibClipColor *previous = strip->colors[1];
    LibClipColor *newest = strip->colors[2];

    strip->colors[0] = previous;
    strip->colors[1] = newest;
    strip->colors[2] = oldest;

    oldest->rgb[0] = rgb[0];
    oldest->rgb[1] = rgb[1];
    oldest->rgb[2] = rgb[2];
    oldest->alpha = alpha;
}

/* Shifts the behind-mask down one vertex and sets the newest bit when the new vertex is behind the near plane.
 * The sign bit is tested directly, so -0.0 counts as behind, as it does in the original. */
static u32 clip_strip_update_behind_mask(void)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    LibClipPos *newest = strip->pos[2];
    u32 mask = strip->behind_mask >> 1;

    if ((*(const u32 *)&newest->inv_w & 0x80000000u) != 0u) {
        mask |= LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = mask;
    return mask;
}

/* Near-plane clipper for a Gouraud strip: stores the new vertex, then emits the triangle edges that the
 * oldest two vertices complete and installs the vertex handler for the next vertex. */
void Lib_ClipStripColorVertex3(const f32 *pos4, const f32 *rgb, f32 alpha)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    u32 mask;

    strip->parity ^= 1u;
    clip_strip_store_pos(pos4);
    clip_strip_store_color(rgb, alpha);
    mask = clip_strip_update_behind_mask();
    if (mask == LIB_CLIP_BEHIND_ALL) {
        return;
    }

    switch (mask & (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_PREV)) {
    case 0:
        Lib_VtxEmitColorAF(strip->pos[0], strip->colors[0]);
        Lib_VtxEmitColorAF(strip->pos[1], strip->colors[1]);
        if (strip->behind_mask == 0u) {
            Lib_VtxEmitColorAF(strip->pos[2], strip->colors[2]);
            g_clipVertexColorFn = Lib_ClipStripColorInside;
        } else {
            g_clipVertexColorFn = Lib_ClipStripColorClipped;
        }
        break;
    case LIB_CLIP_BEHIND_OLDEST:
        Lib_ClipStripColorEmitNear(strip->pos[0], strip->colors[0], strip->pos[1], strip->colors[1]);
        Lib_VtxEmitColorAF(strip->pos[1], strip->colors[1]);
        g_clipVertexColorFn = Lib_ClipStripColorClipped;
        break;
    case LIB_CLIP_BEHIND_PREV:
        Lib_VtxEmitColorAF(strip->pos[0], strip->colors[0]);
        Lib_ClipStripColorEmitNear(strip->pos[1], strip->colors[1], strip->pos[0], strip->colors[0]);
        g_clipVertexColorFn = Lib_ClipStripColorClipped;
        break;
    default:
        g_clipVertexColorFn = Lib_ClipStripColorClipped;
        break;
    }
}
