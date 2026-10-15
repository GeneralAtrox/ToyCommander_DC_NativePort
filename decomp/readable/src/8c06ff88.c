#include "game.h"

/* Adds one vertex to the clipped colour strip. The last three positions and colours rotate, the new vertex
 * is written into the oldest slots, and the vertex handler for the next vertex is chosen. */
void Lib_ClipStripColorClipped(const f32 *pos4, const f32 *rgb, f32 alpha)
{
    const LibClipPos *pos = (const LibClipPos *)pos4;
    LibClipColorStrip *strip = &g_clipColorStrip;
    LibClipPos *oldest_pos;
    LibClipColor *oldest_color;
    u32 old_mask;
    u32 behind_mask;
    u32 flushed;
    u32 *ta_vertex;

    old_mask = strip->behind_mask;
    behind_mask = old_mask >> 1;
    /* The sign bit of inv_w (not the float compare) marks a vertex behind the near plane. */
    if (*(const s32 *)&pos->inv_w < 0) {
        behind_mask |= LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = behind_mask;

    flushed = Lib_ClipStripColorFlush(old_mask, 0);

    strip->parity ^= 1;

    oldest_pos = strip->pos[0];
    oldest_pos->depth = pos->depth;
    oldest_pos->x = pos->x;
    oldest_pos->y = pos->y;
    oldest_pos->inv_w = pos->inv_w;
    strip->pos[0] = strip->pos[1];
    strip->pos[1] = strip->pos[2];
    strip->pos[2] = oldest_pos;

    oldest_color = strip->colors[0];
    strip->colors[0] = strip->colors[1];
    strip->colors[1] = strip->colors[2];
    strip->colors[2] = oldest_color;
    oldest_color->rgb[0] = rgb[0];
    oldest_color->rgb[1] = rgb[1];
    oldest_color->rgb[2] = rgb[2];
    oldest_color->alpha = alpha;

    if (flushed == 0) {
        if (behind_mask == 0) {
            Lib_VtxEmitColorAF(strip->pos[2], oldest_color);
            g_clipVertexColorFn = Lib_ClipStripColorInside;
        }
    } else {
        /* The previous TA vertex was the last of the strip. */
        ta_vertex = (u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE);
        *ta_vertex = PVR_PCW_VERTEX_END;
        if (strip->behind_mask == LIB_CLIP_BEHIND_ALL) {
            g_clipVertexColorFn = Lib_ClipStripColorVertex3;
        }
    }
}
