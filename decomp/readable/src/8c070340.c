#include "game.h"

/* Sign bit of a float, read from its bits (so a negative value counts whatever it compares as). */
static u32 f32_sign_bit(f32 value)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u >> 31;
}

/* Pushes one vertex of a textured strip into the three-slot history: the oldest slot is reused for the new vertex
 * and becomes the newest. The behind-the-near-plane bits are shifted along with it. If no vertex of the strip is
 * behind the plane, the new vertex is emitted now; otherwise the vertex handler switches to the clipping version. */
void Lib_ClipStripTexInside(const f32 *pos4, const f32 *uv, const f32 *baseRgb, const f32 *offsetRgb, f32 alpha)
{
    LibClipTexStrip *strip = &g_clipTexStrip;
    LibClipPos *newPos;
    LibClipTexAttr *newAttr;
    u32 behindMask;
    s32 i;

    strip->parity ^= 1;

    newPos = strip->pos[0];
    newPos->depth = pos4[0];
    newPos->x = pos4[1];
    newPos->y = pos4[2];
    newPos->inv_w = pos4[3];
    strip->pos[0] = strip->pos[1];
    strip->pos[1] = strip->pos[2];
    strip->pos[2] = newPos;

    newAttr = strip->attrs[0];
    strip->attrs[0] = strip->attrs[1];
    strip->attrs[1] = strip->attrs[2];
    strip->attrs[2] = newAttr;

    for (i = 0; i < 3; i++) {
        newAttr->offset_rgb[i] = offsetRgb[i];
    }
    for (i = 0; i < 3; i++) {
        newAttr->base_rgb[i] = baseRgb[i];
    }
    for (i = 0; i < 2; i++) {
        newAttr->uv[i] = uv[i];
    }
    newAttr->alpha = alpha;

    behindMask = strip->behind_mask >> 1;
    if (f32_sign_bit(newPos->inv_w) != 0) {
        behindMask |= LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = behindMask;

    if (behindMask != 0) {
        g_clipVertexTexFn = Lib_ClipStripTexClipped;
        return;
    }

    sh4_set_r(14, sh4_r(14));
    Lib_VtxEmitTexF(newPos, newAttr, alpha);
}
