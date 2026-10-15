#include "game.h"

/* True when the sign bit of v is set (negative, -0.0 or a negative NaN): a bit test, not a comparison. */
static int f32_sign_is_set(f32 v)
{
    union {
        u32 u;
        f32 f;
    } c;
    c.f = v;
    return (c.u & 0x80000000u) != 0u;
}

/* Adds one vertex to the textured strip: its position and attributes take the newest slot, the oldest drops out.
 * Then the near-plane cases emit the cut edge and set the vertex routine for the rest of the strip. */
void Lib_ClipStripTexVertex3(const f32 *pos4, const f32 *uv, const f32 *baseRgb, const f32 *offsetRgb, f32 alpha)
{
    LibClipTexStrip *strip = &g_clipTexStrip;
    LibClipPos *newPos;
    LibClipTexAttr *newAttr;
    LibClipPos *oldPos;
    LibClipTexAttr *oldAttr;
    u32 behind;

    strip->parity ^= 1u;

    /* The oldest slot is overwritten by the new position, then it becomes the newest. */
    oldPos = strip->pos[0];
    oldPos->depth = pos4[0];
    oldPos->x = pos4[1];
    oldPos->y = pos4[2];
    oldPos->inv_w = pos4[3];
    strip->pos[0] = strip->pos[1];
    strip->pos[1] = strip->pos[2];
    strip->pos[2] = oldPos;

    oldAttr = strip->attrs[0];
    strip->attrs[0] = strip->attrs[1];
    strip->attrs[1] = strip->attrs[2];
    strip->attrs[2] = oldAttr;

    newAttr = strip->attrs[2];
    newAttr->offset_rgb[0] = offsetRgb[0];
    newAttr->offset_rgb[1] = offsetRgb[1];
    newAttr->offset_rgb[2] = offsetRgb[2];
    newAttr->base_rgb[0] = baseRgb[0];
    newAttr->base_rgb[1] = baseRgb[1];
    newAttr->base_rgb[2] = baseRgb[2];
    newAttr->uv[0] = uv[0];
    newAttr->uv[1] = uv[1];
    newAttr->alpha = alpha;

    /* Behind-the-plane history shifts down one vertex; the new vertex is behind if its inv_w is negative. */
    newPos = strip->pos[2];
    behind = strip->behind_mask >> 1;
    if (f32_sign_is_set(newPos->inv_w)) {
        behind = behind | LIB_CLIP_BEHIND_NEWEST;
    }
    strip->behind_mask = behind;
    if (behind == LIB_CLIP_BEHIND_ALL) {
        return;
    }

    behind = behind & (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_PREV);
    if (behind == 0u) {
        Lib_VtxEmitTexF(strip->pos[0], strip->attrs[0], alpha);
        Lib_VtxEmitTexF(strip->pos[1], strip->attrs[1], alpha);
        if (strip->behind_mask != 0u) {
            g_clipVertexTexFn = Lib_ClipStripTexClipped;
            return;
        }
        Lib_VtxEmitTexF(strip->pos[2], strip->attrs[2], alpha);
        g_clipVertexTexFn = Lib_ClipStripTexInside;
        return;
    }
    if (behind == LIB_CLIP_BEHIND_OLDEST) {
        Lib_ClipStripTexEmitNear(strip->pos[0], strip->attrs[0], strip->pos[1], strip->attrs[1]);
        Lib_VtxEmitTexF(strip->pos[1], strip->attrs[1], alpha);
    } else if (behind == LIB_CLIP_BEHIND_PREV) {
        Lib_VtxEmitTexF(strip->pos[0], strip->attrs[0], alpha);
        Lib_ClipStripTexEmitNear(strip->pos[1], strip->attrs[1], strip->pos[0], strip->attrs[0]);
    }
    g_clipVertexTexFn = Lib_ClipStripTexClipped;
}
