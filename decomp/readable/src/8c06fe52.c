#include "game.h"

/* Emits one vertex colour. r14 is live runtime state, so it is read right before the call. */
static void emit_vertex_color(const LibClipPos *pos, const LibClipColor *color)
{
    sh4_set_r(14, sh4_r(14));
    Lib_VtxEmitColorAF(pos, color);
}

/* Emits the strip edge between two vertices. r14 is live runtime state, read before the call. */
static void emit_near_edge(const LibClipPos *posA, const LibClipColor *colorA,
                           const LibClipPos *posB, const LibClipColor *colorB)
{
    sh4_set_r(14, sh4_r(14));
    Lib_ClipStripColorEmitNear(posA, colorA, posB, colorB);
}

/* The original's `pref @r14; add #0x20,r14`: the pref sends the 32-byte store-queue slot at r14. The
 * original never stored to that slot, so the queue still holds the block sent 0x40 bytes earlier:
 * copy those 32 bytes forward, then advance the live r14 by 0x20. */
static void store_queue_pref_advance(void)
{
    u32 slot = sh4_r(14);
    u32 i;
    /* pref only sends when the slot is in the store-queue window; elsewhere it does nothing. */
    if (slot >= 0xe0000000u && slot < 0xe4000000u) {
        u32 *dst = (u32 *)(uintptr_t)slot;
        u32 *src = (u32 *)(uintptr_t)(slot - 0x40u);
        for (i = 0u; i < 8u; i++) {
            dst[i] = src[i];
        }
    }
    sh4_set_r(14, slot + 0x20u);
}

/* Flushes the clip strip after the vertex with the given behind-near-plane mask: emits the
 * vertices and edges that are still needed. Returns the stack word `last` the original passes back. */
u32 Lib_ClipStripColorFlush(u32 behindMask, s32 last)
{
    LibClipColorStrip *strip = &g_clipColorStrip;
    LibClipPos *oldestPos = strip->pos[0];
    LibClipColor *oldestColor = strip->colors[0];
    LibClipPos *newestPos = strip->pos[2];
    LibClipColor *newestColor = strip->colors[2];
    u32 stored = (u32)last;

    if (behindMask == LIB_CLIP_BEHIND_PREV) {
        emit_vertex_color(newestPos, newestColor);
        emit_near_edge(strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        if (stored == 0u) {
            store_queue_pref_advance();
        }
        return stored;
    }
    if (behindMask == (LIB_CLIP_BEHIND_PREV | LIB_CLIP_BEHIND_OLDEST)) {
        emit_near_edge(oldestPos, oldestColor, strip->pos[2], strip->colors[2]);
        emit_near_edge(strip->pos[1], strip->colors[1], strip->pos[2], strip->colors[2]);
        emit_vertex_color(strip->pos[2], strip->colors[2]);
        return stored;
    }
    if (behindMask == LIB_CLIP_BEHIND_NEWEST) {
        emit_near_edge(newestPos, newestColor, oldestPos, oldestColor);
        if (stored == 0u) {
            store_queue_pref_advance();
        }
        emit_near_edge(strip->pos[2], strip->colors[2], strip->pos[1], strip->colors[1]);
        return stored;
    }
    if (behindMask == (LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near_edge(newestPos, newestColor, strip->pos[1], strip->colors[1]);
        return stored;
    }
    if (behindMask == (LIB_CLIP_BEHIND_PREV | LIB_CLIP_BEHIND_NEWEST)) {
        emit_near_edge(newestPos, newestColor, oldestPos, oldestColor);
        return 1u;
    }

    /* default: the strip's oldest-to-newest edge, then the newest vertex colour */
    emit_near_edge(oldestPos, oldestColor, newestPos, newestColor);
    if (stored == 0u) {
        store_queue_pref_advance();
    }
    emit_vertex_color(strip->pos[2], strip->colors[2]);
    return stored;
}
