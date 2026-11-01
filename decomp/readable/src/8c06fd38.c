#include "game.h"

/* A model of the SH-4 store queues behind r14. A store into the window 0xe0000000..0xe3ffffff lands in RAM and
 * also fills its byte of the queue selected by address bit 5; pref sends that queue to its 32-byte block: the
 * bytes stored since, the rest from the block the queue last held. */
typedef struct StoreQueue {
    u32 from;        /* window block the queue last held (0: none) */
    u32 marked;      /* bytes stored since the last send */
    u8 bytes[32];    /* their values */
    u32 src[32];     /* bytes a callee stored: their window address (0: none) */
} StoreQueue;

static int SQ_InWindow(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* Whether two window addresses map onto the same RAM byte. */
static int SQ_SameRam(u32 x, u32 y)
{
    return ((x ^ y) & 0x00ffffffu) == 0;
}

static void SQ_Hold(StoreQueue *queues, u32 block)
{
    StoreQueue *q;
    u32 j;

    if (!SQ_InWindow(block)) {
        return;
    }
    q = &queues[(block >> 5) & 1u];
    q->from = block & 0xffffffe0u;
    q->marked = 0;
    for (j = 0; j < 32u; j++) {
        q->src[j] = 0;
    }
}

static void SQ_Start(StoreQueue *queues, u32 ptr)
{
    u32 line;
    u32 k;
    u32 j;

    for (k = 0; k < 2u; k++) {
        queues[k].from = 0;
        queues[k].marked = 0;
        for (j = 0; j < 32u; j++) {
            queues[k].src[j] = 0;
            queues[k].bytes[j] = 0;
        }
    }
    line = ptr & 0xffffffe0u;
    if (!SQ_InWindow(line)) {
        return;
    }
    SQ_Hold(queues, line - 0x20u);
    if (ptr != line) {
        /* The bytes below ptr in its line are the stream's earlier stores: its queue holds that line. */
        SQ_Hold(queues, line);
    } else {
        SQ_Hold(queues, line - 0x40u);
    }
}

/* Records a 32-bit store of value at addr. */
static void SQ_Store(StoreQueue *queues, u32 addr, u32 value)
{
    u32 i;

    for (i = 0; i < 4u; i++) {
        u32 byteAddr = addr + i;
        StoreQueue *q;

        if (!SQ_InWindow(byteAddr)) {
            continue;
        }
        q = &queues[(byteAddr >> 5) & 1u];
        q->marked |= 1u << (byteAddr & 31u);
        q->bytes[byteAddr & 31u] = (u8)(value >> (8u * i));
        q->src[byteAddr & 31u] = 0;
    }
}

static void SQ_StoreF(StoreQueue *queues, u32 addr, f32 value)
{
    union { u32 u; f32 f; } bits;

    bits.f = value;
    SQ_Store(queues, addr, bits.u);
}

/* A callee stored count bytes at addr: they stay as it left them. */
static void SQ_CalleeStored(StoreQueue *queues, u32 addr, u32 count)
{
    u32 j;

    for (j = 0; j < count; j++) {
        u32 byteAddr = addr + j;
        StoreQueue *q;

        if (!SQ_InWindow(byteAddr)) {
            continue;
        }
        q = &queues[(byteAddr >> 5) & 1u];
        q->marked &= ~(1u << (byteAddr & 31u));
        q->src[byteAddr & 31u] = byteAddr;
    }
}

/* r14 moved from before to after across a call: the blocks passed were sent. */
static void SQ_Moved(StoreQueue *queues, u32 before, u32 after)
{
    u32 block;

    if (!SQ_InWindow(before) || after <= before || after - before > 0x1000u) {
        return;
    }
    for (block = before & 0xffffffe0u; block < after; block += 0x20u) {
        SQ_Hold(queues, block);
    }
}

static void SQ_Pref(StoreQueue *queues, u32 addr)
{
    StoreQueue *q;
    u8 *dst;
    u8 out[32];
    u32 to;
    u32 from;
    u32 j;

    if (!SQ_InWindow(addr)) {
        return;
    }
    q = &queues[(addr >> 5) & 1u];
    to = addr & 0xffffffe0u;
    from = q->from ? q->from : to;
    dst = (u8 *)(uintptr_t)to;
    for (j = 0; j < 32u; j++) {
        if ((q->marked >> j) & 1u) {
            out[j] = q->bytes[j];
        } else if (q->src[j]) {
            out[j] = SQ_SameRam(q->src[j], to + j) ? 0 : *(const u8 *)(uintptr_t)q->src[j];
        } else {
            out[j] = SQ_SameRam(from, to) ? 0 : *(const u8 *)(uintptr_t)(from + j);
        }
    }
    for (j = 0; j < 32u; j++) {
        int write;

        if ((q->marked >> j) & 1u) {
            write = 1;
        } else if (q->src[j]) {
            write = !SQ_SameRam(q->src[j], to + j);
        } else {
            write = !SQ_SameRam(from, to);
        }
        if (write) {
            dst[j] = out[j];
        }
    }
    q->from = to;
    q->marked = 0;
    for (j = 0; j < 32u; j++) {
        q->src[j] = 0;
    }
}

/* Writes the TA vertex where the strip edge a-b crosses the near plane, lerping its colour from colorA to
 * colorB, then a vertex header with g_vtxAlpha, and steps r14 past them. */
void Lib_ClipStripColorEmitNear(const LibClipPos *a, const LibClipColor *colorA, const LibClipPos *b, const LibClipColor *colorB)
{
    StoreQueue queues[2];
    LibPvrVertexColorF *vertex;
    LibPvrVertexColorF *next;
    f32 nearZ;
    f32 invNearZ;
    f32 depthDelta;
    f32 absDelta;
    f32 t;
    f32 xDelta;
    f32 yDelta;
    f32 x;
    f32 y;
    u32 savedR13;
    u32 vertexAddr;
    u32 nextAddr;

    vertexAddr = sh4_r(14);
    SQ_Start(queues, vertexAddr);
    savedR13 = sh4_r(13);
    vertex = (LibPvrVertexColorF *)(uintptr_t)vertexAddr;

    depthDelta = a->depth - b->depth;
    nearZ = g_nearZ;
    invNearZ = g_invNearZ;
    absDelta = depthDelta;
    if (depthDelta < 0.0f) {
        absDelta = -depthDelta;
    }
    if (absDelta > 1e-6f) {
        t = (a->depth - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }

    *(f32 *)&vertex->pcw = nearZ;
    SQ_StoreF(queues, vertexAddr, nearZ);
    vertex->z = invNearZ;
    SQ_StoreF(queues, vertexAddr + 0xcu, invNearZ);

    xDelta = b->x * b->depth - a->x;
    yDelta = b->y * b->depth - a->y;
    x = sh4_fmac(t, xDelta, a->x) * invNearZ;
    vertex->x = x;
    SQ_StoreF(queues, vertexAddr + 0x4u, x);
    y = sh4_fmac(t, yDelta, a->y) * invNearZ;
    vertex->y = y;
    SQ_StoreF(queues, vertexAddr + 0x8u, y);

    sh4_set_r(13, vertexAddr);
    Lib_VtxLerpColorF(vertex, colorA, colorB, t);
    SQ_CalleeStored(queues, vertexAddr + 0x10u, 0x10u);
    SQ_Moved(queues, vertexAddr, sh4_r(14));

    nextAddr = sh4_r(14);
    next = (LibPvrVertexColorF *)(uintptr_t)nextAddr;
    next->pcw = PVR_PCW_VERTEX;
    SQ_Store(queues, nextAddr, PVR_PCW_VERTEX);
    next->a = g_vtxAlpha;
    SQ_StoreF(queues, nextAddr + 0x10u, next->a);
    SQ_Pref(queues, nextAddr + 0x10u);

    sh4_set_r(14, nextAddr + PVR_VERTEX_SIZE);
    sh4_set_r(13, savedR13);
}
