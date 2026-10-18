#include "game.h"

/* Emit one strip vertex. The callee writes it at the live output pointer r14 and advances r14 itself. */
static void emit_vertex(const LibClipPos *pos, const LibClipColor *color)
{
    sh4_set_r(14, sh4_r(14));
    Lib_VtxEmitColorAF(pos, color);
}

/* Emit the near-plane edge between two strip vertices at the live output pointer r14. */
static void emit_near(const LibClipPos *a, const LibClipColor *colorA,
                      const LibClipPos *b, const LibClipColor *colorB)
{
    sh4_set_r(14, sh4_r(14));
    Lib_ClipStripColorEmitNear(a, colorA, b, colorB);
}

/* Skip one 32-byte output slot. The original's prefetch of that slot does not change memory. */
static void advance_output(void)
{
    sh4_set_r(14, sh4_r(14) + 0x20u);
}

/* Flush the clipped strip for the given behind-the-near-plane mask. The slots are oldest, previous, newest.
 * Returns `last`, except that the PREV|NEWEST mask returns 1. When `last` is 0, the output pointer
 * advances by one slot after the first edge. */
u32 Lib_ClipStripColorFlush(u32 behindMask, s32 last)
{
    LibClipColorStrip *strip = &g_clipColorStrip;

    if (behindMask == LIB_CLIP_BEHIND_PREV) {
        emit_vertex(strip->pos[2], strip->colors[2]);
        emit_near(strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        if (last == 0) {
            advance_output();
        }
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_PREV)) {
        emit_near(strip->pos[0], strip->colors[0], strip->pos[2], strip->colors[2]);
        emit_near(strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        emit_vertex(strip->pos[2], strip->colors[2]);
        return (u32)last;
    }
    if (behindMask == LIB_CLIP_BEHIND_NEWEST) {
        emit_near(strip->pos[2], strip->colors[2], strip->pos[0], strip->colors[0]);
        if (last == 0) {
            advance_output();
        }
        emit_near(strip->pos[2], strip->colors[2], strip->pos[1], strip->colors[1]);
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near(strip->pos[2], strip->colors[2], strip->pos[1], strip->colors[1]);
        return (u32)last;
    }
    if (behindMask == (LIB_CLIP_BEHIND_PREV | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near(strip->pos[2], strip->colors[2], strip->pos[0], strip->colors[0]);
        return 1u;
    }

    emit_near(strip->pos[0], strip->colors[0], strip->pos[2], strip->colors[2]);
    if (last == 0) {
        advance_output();
    }
    emit_vertex(strip->pos[2], strip->colors[2]);
    return (u32)last;
}
