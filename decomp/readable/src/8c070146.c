#include "game.h"

/* True when the float's sign bit is set (negative, -0.0 and -NaN included). */
static s32 Lib_ClipIsSignBitSet(f32 value)
{
    return *(const s32 *)&value < 0;
}

/* Stores a strip vertex in the newest slot of g_clipColorStrip, marks it behind the near plane when its
 * inverse depth is negative, and sends the next vertex to Lib_ClipStripColorVertex3. */
void Lib_ClipStripColorVertex2(const f32 *pos4, const f32 *rgb, f32 alpha)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    const LibClipPos *src = (const LibClipPos *)pos4;
    LibClipPos *pos;
    LibClipColor *color;
    f32 depth;
    f32 x;
    f32 y;
    f32 inv_w;
    u32 behind_mask;

    strip->parity = 1;

    /* Word order matches the original copy, in case the buffers overlap. */
    pos = strip->pos[2];
    x = src->x;
    depth = src->depth;
    pos->depth = depth;
    pos->x = x;
    inv_w = src->inv_w;
    y = src->y;
    pos->y = y;
    pos->inv_w = inv_w;

    color = strip->colors[2];
    color->rgb[0] = rgb[0];
    color->rgb[1] = rgb[1];
    color->rgb[2] = rgb[2];
    color->alpha = alpha;

    behind_mask = strip->behind_mask >> 1;
    if (Lib_ClipIsSignBitSet(pos->inv_w))
    {
        behind_mask |= LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = behind_mask;

    g_clipVertexColorFn = Lib_ClipStripColorVertex3;
}
