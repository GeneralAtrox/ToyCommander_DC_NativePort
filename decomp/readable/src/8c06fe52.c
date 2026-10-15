#include "game.h"

/* Emit one strip vertex; the callee reads r14 as runtime state. */
static void emit_vertex(u32 r14, const LibClipPos *pos, const LibClipColor *color)
{
    sh4_set_r(14, r14);
    Lib_VtxEmitColorAF(pos, color);
}

/* Emit the near-plane edge between two strip vertices; the callee reads r14 as runtime state. */
static void emit_near(u32 r14, const LibClipPos *a, const LibClipColor *colorA,
                      const LibClipPos *b, const LibClipColor *colorB)
{
    sh4_set_r(14, r14);
    Lib_ClipStripColorEmitNear(a, colorA, b, colorB);
}

/* Flush the clipped strip for the given behind-the-near-plane mask. Slots are oldest, previous, newest.
 * The result is `last` unless the mask is PREV|NEWEST, which returns 1. When `last` is 0, the
 * r14 output pointer advances by 0x20 after the edge that is emitted first. */
u32 Lib_ClipStripColorFlush(u32 behindMask, s32 last)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    u32 r14 = sh4_r(14);

    if (behindMask == LIB_CLIP_BEHIND_PREV) {
        emit_vertex(r14, strip->pos[2], strip->colors[2]);
        emit_near(r14, strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        if (last == 0) {
            r14 += 0x20u;
            sh4_set_r(14, r14);
        }
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_PREV)) {
        emit_near(r14, strip->pos[0], strip->colors[0], strip->pos[2], strip->colors[2]);
        emit_near(r14, strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        emit_vertex(r14, strip->pos[2], strip->colors[2]);
        return (u32)last;
    }
    if (behindMask == LIB_CLIP_BEHIND_NEWEST) {
        emit_near(r14, strip->pos[2], strip->colors[2], strip->pos[0], strip->colors[0]);
        if (last == 0) {
            r14 += 0x20u;
            sh4_set_r(14, r14);
        }
        emit_near(r14, strip->pos[2], strip->colors[2], strip->pos[1], strip->colors[1]);
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near(r14, strip->pos[2], strip->colors[2], strip->pos[1], strip->colors[1]);
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_PREV | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near(r14, strip->pos[2], strip->colors[2], strip->pos[0], strip->colors[0]);
        return 1u;
    }

    emit_near(r14, strip->pos[0], strip->colors[0], strip->pos[2], strip->colors[2]);
    if (last == 0) {
        r14 += 0x20u;
        sh4_set_r(14, r14);
    }
    emit_vertex(r14, strip->pos[2], strip->colors[2]);
    return (u32)last;
}
