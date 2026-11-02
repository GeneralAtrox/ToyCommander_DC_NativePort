#include "game.h"

/* ---- Store-queue model ----
 * r14 may point into the store-queue window (0xe0000000..0xe3ffffff), which maps onto RAM. A store there also
 * fills its bytes of one of the two 32-byte queues (address bit 5); pref sends a queue to its line: the bytes
 * stored since, the rest from the line the queue last held (its old contents). */
typedef struct SqQueue {
    u32 from;        /* window address of the line the queue last held, 0 = none */
    u32 marked;      /* bytes stored since */
    u8 bytes[32];    /* their values */
    u32 src[32];     /* a callee's bytes: the window address they were stored to, 0 = none */
} SqQueue;

enum {
    SQ_LINE_MASK = ~0x1f,    /* the start of a 32-byte line */
    SQ_RAM_MASK = 0x00ffffff /* the RAM offset the window maps to */
};

static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

static SqQueue *sq_queue_of(SqQueue *queues, u32 addr)
{
    return &queues[(addr >> 5) & 1u];
}

/* The queue of line now holds that line's contents. */
static void sq_hold(SqQueue *queues, u32 line)
{
    SqQueue *queue;
    u32 i;

    if (!sq_in_window(line)) {
        return;
    }
    queue = sq_queue_of(queues, line);
    queue->from = line & SQ_LINE_MASK;
    queue->marked = 0;
    for (i = 0; i < 32u; i++) {
        queue->src[i] = 0;
    }
}

/* At entry the queues hold the two lines below the write pointer. */
static void sq_init(SqQueue *queues, u32 ptr)
{
    u32 line = ptr & SQ_LINE_MASK;
    u32 k;
    u32 i;

    for (k = 0; k < 2u; k++) {
        queues[k].from = 0;
        queues[k].marked = 0;
        for (i = 0; i < 32u; i++) {
            queues[k].src[i] = 0;
        }
    }
    if (sq_in_window(line)) {
        SqQueue *queue = sq_queue_of(queues, line);

        sq_hold(queues, line - 0x40u);
        sq_hold(queues, line - 0x20u);
        /* The bytes below ptr in its line are the stream's earlier stores: they keep what is there. */
        for (i = 0; i < (ptr & 0x1fu); i++) {
            queue->src[i] = line + i;
        }
    }
}

static void sq_store32(SqQueue *queues, u32 *dst, u32 value)
{
    u32 addr = (u32)(uintptr_t)dst;
    u32 i;

    *dst = value;
    for (i = 0; i < 4u; i++) {
        u32 byte_addr = addr + i;
        SqQueue *queue;

        if (!sq_in_window(byte_addr)) {
            continue;
        }
        queue = sq_queue_of(queues, byte_addr);
        queue->marked |= 1u << (byte_addr & 31u);
        queue->bytes[byte_addr & 31u] = (u8)(value >> (8u * i));
        queue->src[byte_addr & 31u] = 0;
    }
}

static void sq_store_f32(SqQueue *queues, f32 *dst, f32 value)
{
    union {
        u32 bits;
        f32 f;
    } conv;

    conv.f = value;
    sq_store32(queues, (u32 *)dst, conv.bits);
}

/* A callee stored count bytes at base + offset: in the window they are its own. */
static void sq_callee_stored(SqQueue *queues, u32 base, u32 offset, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        u32 byte_addr = base + offset + i;
        SqQueue *queue;

        if (!sq_in_window(byte_addr)) {
            continue;
        }
        queue = sq_queue_of(queues, byte_addr);
        queue->marked &= ~(1u << (byte_addr & 31u));
        queue->src[byte_addr & 31u] = byte_addr;
    }
}

/* A callee advanced the write pointer from old_ptr to new_ptr, sending the lines in between. */
static void sq_moved(SqQueue *queues, u32 old_ptr, u32 new_ptr)
{
    u32 line;

    if (!sq_in_window(old_ptr) || new_ptr <= old_ptr || new_ptr - old_ptr > 0x1000u) {
        return;
    }
    for (line = old_ptr & SQ_LINE_MASK; line < new_ptr; line += 0x20u) {
        sq_hold(queues, line);
    }
}

/* pref: send the queue of addr's line to that line. */
static void sq_send(SqQueue *queues, u32 addr)
{
    SqQueue *queue;
    u32 line;
    u32 from;
    u8 out[32];
    u8 write[32];
    u32 ram;
    u32 i;

    if (!sq_in_window(addr)) {
        return;
    }
    queue = sq_queue_of(queues, addr);
    line = addr & SQ_LINE_MASK;
    from = queue->from ? queue->from : line;
    /* The window maps onto RAM: send to and read from the RAM lines (the region g_vtxAlpha lives in). */
    ram = (u32)(uintptr_t)&g_vtxAlpha & ~SQ_RAM_MASK;
    line = ram | (line & SQ_RAM_MASK);
    from = ram | (from & SQ_RAM_MASK);
    for (i = 0; i < 32u; i++) {
        out[i] = 0;
        write[i] = 0;
        if ((queue->marked >> i) & 1u) {
            out[i] = queue->bytes[i];
            write[i] = 1;
        } else if (queue->src[i]) {
            if ((queue->src[i] & SQ_RAM_MASK) != ((line + i) & SQ_RAM_MASK)) {
                out[i] = *(const u8 *)(uintptr_t)(ram | (queue->src[i] & SQ_RAM_MASK));
                write[i] = 1;
            }
        } else if ((from & SQ_RAM_MASK) != (line & SQ_RAM_MASK)) {
            out[i] = *(const u8 *)(uintptr_t)(from + i);
            write[i] = 1;
        }
    }
    for (i = 0; i < 32u; i++) {
        if (write[i]) {
            *(u8 *)(uintptr_t)(line + i) = out[i];
        }
    }
    queue->from = addr & SQ_LINE_MASK;
    queue->marked = 0;
    for (i = 0; i < 32u; i++) {
        queue->src[i] = 0;
    }
}

/* Emits the vertex where the edge posA..B crosses the near plane (B is read from attrB as a LibClipPos), lerps
 * the texture attributes of posB and attrA into it, then writes the strip's next two TA slots. */
void Lib_VtxEmitNearTex(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    const LibClipPos *edgeB = (const LibClipPos *)(const void *)attrB;
    SqQueue queues[2];
    u32 saved_r13 = sh4_r(13);
    u32 start = sh4_r(14);
    u32 next;
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)start;
    f32 nearZ;
    f32 invNearZ;
    f32 ddepth;
    f32 t;
    f32 bdepth;
    f32 bx;
    f32 by;
    f32 ax;
    f32 ay;
    f32 dx;
    f32 dy;

    sq_init(queues, start);

    ddepth = posA->depth - edgeB->depth;
    invNearZ = g_invNearZ;
    nearZ = g_nearZ;
    if ((ddepth < 0.0f ? -ddepth : ddepth) > 1e-6f) {
        t = (posA->depth - nearZ) / ddepth;
    } else {
        t = 1.0f;
    }

    /* nearZ is parked in the pcw word until the vertex is finished. */
    sq_store_f32(queues, (f32 *)(void *)&vtx->pcw, nearZ);
    sq_store_f32(queues, &vtx->z, invNearZ);

    bx = edgeB->x;
    bdepth = edgeB->depth;
    ax = posA->x;
    bx = bx * bdepth;
    ay = posA->y;
    dx = bx - ax;
    by = edgeB->y * bdepth;
    ax = sh4_fmac(t, dx, ax);
    dy = by - ay;
    sq_store_f32(queues, &vtx->x, ax * invNearZ);
    /* posA->y is read again: the store may have changed it. */
    sq_store_f32(queues, &vtx->y, sh4_fmac(t, dy, posA->y) * invNearZ);

    /* The callee takes the vertex in r13 too. */
    sh4_set_r(13, start);
    sq_callee_stored(queues, start, 0x10u, 8u);
    sq_callee_stored(queues, start, 0x24u, 12u);
    sq_callee_stored(queues, start, 0x34u, 12u);
    Lib_VtxLerpTexAttr(vtx, (const LibClipTexAttr *)(const void *)posB, attrA, t);
    next = sh4_r(14);
    sq_moved(queues, start, next);

    vtx = (LibPvrVertexTexF *)(uintptr_t)next;
    sq_store32(queues, &vtx->pcw, PVR_PCW_VERTEX);
    sq_send(queues, next);
    sq_store_f32(queues, &vtx->base_a, g_vtxAlpha);
    sq_send(queues, next + PVR_VERTEX_SIZE);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, next + 2u * PVR_VERTEX_SIZE);
}
