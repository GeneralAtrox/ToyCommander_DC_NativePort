#include "game.h"

/* Bit-level fabs (clears the sign bit). */
static f32 f_abs(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

static u32 in_queue_window(u32 a)
{
    return a - 0xe0000000u < 0x04000000u;
}

/* Marks the queue bytes of [a, a + n) that belong to the queue with parity k. */
static u32 queue_keep(u32 keep, u32 a, u32 n, u32 k)
{
    u32 i;

    for (i = 0u; i < n; i++) {
        if (in_queue_window(a + i) && (((a + i) >> 5) & 1u) == k) {
            keep |= 1u << ((a + i) & 31u);
        }
    }
    return keep;
}

/* The pref after the record sends its store queue: the bytes not stored since the queue last held a block
 * come from that block. entry is r14 at entry (the first record), record the record after the call. */
static void queue_send(u32 entry, u32 record)
{
    u32 block = (record + 16u) & 0xffffffe0u;
    u32 k = (block >> 5) & 1u;
    u32 line = entry & 0xffffffe0u;
    u32 from = 0u;
    u32 keep = 0u;
    u32 b;
    u32 j;
    u8 *dst;
    u8 *src;

    if (!in_queue_window(block)) {
        return;
    }
    if (in_queue_window(entry)) {
        b = (((line >> 5) & 1u) == k) ? line - 0x40u : line - 0x20u;
        if (in_queue_window(b)) {
            from = b;
        }
        /* The stream's earlier stores below the record in its line, this function's stores and the callee's
         * (bytes 0x14..0x1f) */
        keep = queue_keep(keep, line, entry - line, k);
        keep = queue_keep(keep, entry, 16u, k);
        keep = queue_keep(keep, entry + 0x14u, 12u, k);
        if (record > entry && record - entry <= 0x1000u) {
            for (b = line; b < record; b += 0x20u) {
                if (((b >> 5) & 1u) == k) {
                    from = b;
                    keep = 0u;
                }
            }
        }
    }
    keep = queue_keep(keep, record, 4u, k);
    keep = queue_keep(keep, record + 16u, 4u, k);
    if (from == 0u || from == block) {
        return;
    }
    dst = (u8 *)(uintptr_t)block;
    src = (u8 *)(uintptr_t)from;
    for (j = 0u; j < 32u; j++) {
        if (!((keep >> j) & 1u)) {
            dst[j] = src[j];
        }
    }
}

/* Emits the strip vertex where the edge from startPos to endPos crosses the near plane (depth = g_nearZ) into
 * the vertex stream at r14: the position on the plane, then Lib_VtxLerpPos interpolates the colours at t. */
void Lib_ClipStripColorCrossNear(const LibClipPos *startPos, const LibClipColor *startColor, const LibClipPos *endPos, const LibClipColor *endColor)
{
    u32 saved_r13 = sh4_r(13);
    u32 record = sh4_r(14);
    u32 next;
    f32 *out = (f32 *)(uintptr_t)record;
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 depth_delta = startPos->depth - endPos->depth;
    f32 t;
    f32 x_at_near;
    f32 y_at_near;

    if (f_abs(depth_delta) > 1e-6f) {
        t = (startPos->depth - near_z) / depth_delta;
    } else {
        t = 1.0f;
    }

    out[0] = near_z;
    out[3] = inv_near_z;
    /* endPos x/y are projected: multiply by depth to get view space */
    x_at_near = sh4_fmac(t, endPos->x * endPos->depth - startPos->x, startPos->x);
    out[1] = x_at_near * inv_near_z;
    y_at_near = sh4_fmac(t, endPos->y * endPos->depth - startPos->y, startPos->y);
    out[2] = y_at_near * inv_near_z;

    sh4_set_r(13, record);
    Lib_VtxLerpPos((s32)record, (u32)(uintptr_t)startColor, (u32)(uintptr_t)endColor, t);

    next = sh4_r(14);
    *(u32 *)(uintptr_t)next = 0xe0000000u;
    *(f32 *)(uintptr_t)(next + 16u) = g_vtxAlpha;
    queue_send(record, next);
    sh4_set_r(13, saved_r13);
    sh4_set_r(14, next + 32u);
}
