#include "game.h"

/* Strip clipper for a vertex that lies in front of the near plane: pushes it into the strip's
 * last-three ring, then emits the triangle or switches to the clipped handler. */
void Lib_ClipStripColorInside(const f32 *pos4, const f32 *rgb, f32 alpha)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    const LibClipPos *src_pos = (const LibClipPos *)pos4;
    LibClipPos *oldest_pos;
    LibClipPos *newest_pos;
    LibClipColor *oldest_color;
    LibClipColor *newest_color;
    u32 behind_mask;

    strip->parity ^= 1u;

    oldest_pos = strip->pos[0];
    *oldest_pos = *src_pos;
    strip->pos[0] = strip->pos[1];
    strip->pos[1] = strip->pos[2];
    strip->pos[2] = oldest_pos;

    oldest_color = strip->colors[0];
    strip->colors[0] = strip->colors[1];
    strip->colors[1] = strip->colors[2];
    strip->colors[2] = oldest_color;

    newest_color = strip->colors[2];
    newest_color->rgb[0] = rgb[0];
    newest_color->rgb[1] = rgb[1];
    newest_color->rgb[2] = rgb[2];
    newest_color->alpha = alpha;

    newest_pos = strip->pos[2];
    behind_mask = strip->behind_mask >> 1;
    /* Sign bit of the stored inv_w, not a float compare: -0.0 also counts as behind. */
    if (*(const s32 *)&newest_pos->inv_w < 0) {
        behind_mask |= LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = behind_mask;

    if (behind_mask != 0u) {
        g_clipVertexColorFn = Lib_ClipStripColorClipped;
        return;
    }

    sh4_set_r(14, sh4_r(14));
    Lib_VtxEmitColorAF(newest_pos, newest_color);
}
