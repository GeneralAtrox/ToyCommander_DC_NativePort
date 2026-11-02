#include "game.h"

/* The SH-4 store queues as the port maps them: a store into the window 0xe0000000..0xe3ffffff lands in RAM and
 * fills its bytes of queue (address bit 5); pref sends the queue to its 32-byte block: the bytes stored since,
 * the rest from the block the queue held before. */
typedef struct StoreQueue {
    u32 heldBlock;      /* block the queue last held (0 = none) */
    u32 storedMask;     /* bit j: byte j was stored since */
    u8 stored[32];
    u32 calleeSrc[32];  /* nonzero: byte j comes from what a callee wrote at that address */
} StoreQueue;

static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* Two window addresses that reach the same RAM byte. */
static int sq_same_ram(u32 x, u32 y)
{
    return ((x ^ y) & 0x00ffffffu) == 0;
}

/* The RAM byte a window address maps onto (RAM is the 16 MB area the globals live in). */
static u8 *sq_ram(u32 addr)
{
    u32 ramBase = (u32)(uintptr_t)&g_nearZ & 0xff000000u;

    return (u8 *)(uintptr_t)(ramBase | (addr & 0x00ffffffu));
}

static StoreQueue *sq_queue(StoreQueue *queues, u32 addr)
{
    return &queues[(addr >> 5) & 1u];
}

static void sq_hold(StoreQueue *queues, u32 block)
{
    StoreQueue *q;
    u32 j;

    if (!sq_in_window(block)) {
        return;
    }
    q = sq_queue(queues, block);
    q->heldBlock = block & ~31u;
    q->storedMask = 0;
    for (j = 0; j < 32u; j++) {
        q->calleeSrc[j] = 0;
    }
}

static void sq_note_store(StoreQueue *queues, u32 addr, u32 size);

static void sq_begin(StoreQueue *queues, u32 ptr)
{
    u32 k;
    u32 j;

    for (k = 0; k < 2u; k++) {
        queues[k].heldBlock = 0;
        queues[k].storedMask = 0;
        for (j = 0; j < 32u; j++) {
            queues[k].calleeSrc[j] = 0;
        }
    }
    if (sq_in_window(ptr & ~31u)) {
        sq_hold(queues, (ptr & ~31u) - 0x40u);
        sq_hold(queues, (ptr & ~31u) - 0x20u);
        /* the bytes of ptr's line below ptr are the stream's earlier stores */
        sq_note_store(queues, ptr & ~31u, ptr & 31u);
    }
}

/* Records the bytes just stored at addr. */
static void sq_note_store(StoreQueue *queues, u32 addr, u32 size)
{
    const u8 *src = (const u8 *)(uintptr_t)addr;
    u32 i;

    for (i = 0; i < size; i++) {
        u32 b = addr + i;
        StoreQueue *q;

        if (!sq_in_window(b)) {
            continue;
        }
        q = sq_queue(queues, b);
        q->storedMask |= 1u << (b & 31u);
        q->stored[b & 31u] = src[i];
        q->calleeSrc[b & 31u] = 0;
    }
}

static void sq_store_f32(StoreQueue *queues, f32 *dst, f32 value)
{
    *dst = value;
    sq_note_store(queues, (u32)(uintptr_t)dst, 4u);
}

static void sq_store_u32(StoreQueue *queues, u32 *dst, u32 value)
{
    *dst = value;
    sq_note_store(queues, (u32)(uintptr_t)dst, 4u);
}

/* A callee stored the bytes in mask (bit j = byte j) through addr. */
static void sq_note_callee(StoreQueue *queues, u32 addr, u64 mask)
{
    u32 j;

    for (j = 0; j < 64u; j++) {
        u32 b = addr + j;
        StoreQueue *q;

        if (!((mask >> j) & 1u) || !sq_in_window(b)) {
            continue;
        }
        q = sq_queue(queues, b);
        q->storedMask &= ~(1u << (b & 31u));
        q->calleeSrc[b & 31u] = b;
    }
}

/* The callee advanced the write pointer from start to end: the queues held the blocks it passed. */
static void sq_note_moved(StoreQueue *queues, u32 start, u32 end)
{
    u32 block;

    if (!sq_in_window(start) || end <= start || end - start > 0x1000u) {
        return;
    }
    for (block = start & ~31u; block < end; block += 0x20u) {
        sq_hold(queues, block);
    }
}

static void sq_pref(StoreQueue *queues, u32 addr)
{
    StoreQueue *q;
    u8 *to;
    u32 toAddr;
    u32 from;
    u8 data[32];
    u32 j;

    if (!sq_in_window(addr)) {
        return;
    }
    q = sq_queue(queues, addr);
    toAddr = addr & ~31u;
    to = sq_ram(toAddr);
    from = q->heldBlock ? q->heldBlock : toAddr;
    for (j = 0; j < 32u; j++) {
        if ((q->storedMask >> j) & 1u) {
            data[j] = q->stored[j];
        } else if (q->calleeSrc[j]) {
            data[j] = sq_same_ram(q->calleeSrc[j], toAddr + j) ? 0 : *sq_ram(q->calleeSrc[j]);
        } else {
            data[j] = sq_same_ram(from, toAddr) ? 0 : *sq_ram(from + j);
        }
    }
    for (j = 0; j < 32u; j++) {
        int sent;

        if ((q->storedMask >> j) & 1u) {
            sent = 1;
        } else if (q->calleeSrc[j]) {
            sent = !sq_same_ram(q->calleeSrc[j], toAddr + j);
        } else {
            sent = !sq_same_ram(from, toAddr);
        }
        if (sent) {
            to[j] = data[j];
        }
    }
    q->heldBlock = toAddr;
    q->storedMask = 0;
    for (j = 0; j < 32u; j++) {
        q->calleeSrc[j] = 0;
    }
}

/* Emits the first of a strip's two new vertices where the edge a-b crosses the near plane:
 * the crossing point is lerped between a and b, then written as a TA vertex at r14. */
void Lib_ClipStripTexEmitNear(const LibClipPos *a, const LibClipTexAttr *attrA, const LibClipPos *b, const LibClipTexAttr *attrB)
{
    StoreQueue queues[2];
    u32 callerR13 = sh4_r(13);
    u32 vertexAddr = sh4_r(14);
    LibClipPos *pos = (LibClipPos *)(uintptr_t)vertexAddr;
    LibPvrVertexTexF *vertex;
    f32 invNearZ;
    f32 nearZ;
    f32 depthDelta;
    f32 t;
    f32 ax;
    f32 ay;
    f32 dx;
    f32 dy;
    u32 next;

    sq_begin(queues, vertexAddr);

    depthDelta = a->depth - b->depth;
    invNearZ = g_invNearZ;
    nearZ = g_nearZ;
    if (depthDelta > 1e-6f || depthDelta < -1e-6f) {
        t = (a->depth - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }

    sq_store_f32(queues, &pos->depth, nearZ);
    sq_store_f32(queues, &pos->inv_w, invNearZ);

    dx = b->x * b->depth;
    ax = a->x;
    ay = a->y;
    dx = dx - ax;
    dy = b->y * b->depth;
    ax = sh4_fmac(t, dx, ax);
    dy = dy - ay;
    sq_store_f32(queues, &pos->x, ax * invNearZ);
    sq_store_f32(queues, &pos->y, sh4_fmac(t, dy, a->y) * invNearZ);

    sh4_set_r(13, vertexAddr);
    vertex = (LibPvrVertexTexF *)(uintptr_t)vertexAddr;
    Lib_VtxLerpTexAttrAlpha(vertex, attrA, attrB, t);
    /* the callee wrote bytes 0x10-0x17, 0x20-0x2f and 0x34-0x3f */
    sq_note_callee(queues, vertexAddr, 0xfff0ffff00ff0000ull);
    sq_note_moved(queues, vertexAddr, sh4_r(14));

    next = sh4_r(14);
    vertex = (LibPvrVertexTexF *)(uintptr_t)next;
    sq_store_u32(queues, &vertex->pcw, PVR_PCW_VERTEX);
    sq_pref(queues, next);

    next += PVR_VERTEX_SIZE;
    vertex = (LibPvrVertexTexF *)(uintptr_t)next;
    sq_store_f32(queues, (f32 *)&vertex->pcw, g_vtxAlpha);
    sq_pref(queues, next);

    sh4_set_r(13, callerR13);
    sh4_set_r(14, next + PVR_VERTEX_SIZE);
}
