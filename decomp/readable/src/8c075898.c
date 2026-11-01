#include "game.h"

enum {
    SQ_LINE_SIZE = 0x20,  /* bytes a store queue sends */
    SQ_LINE_WORDS = 8
};

/* The two SH-4 store queues: SQ0 and SQ1, picked by bit 5 of the address. */
typedef struct StoreQueues {
    u32 line[2][SQ_LINE_WORDS];
} StoreQueues;

static u32 sq_index(u32 addr)
{
    return (addr >> 5) & 1u;
}

static u32 sq_word(u32 addr)
{
    return (addr >> 2) & (SQ_LINE_WORDS - 1u);
}

/* A store into the store-queue window: it lands in its queue, and (the port maps the window onto RAM) in memory. */
static void sq_store(StoreQueues *sq, u32 addr, u32 value)
{
    sq->line[sq_index(addr)][sq_word(addr)] = value;
    *(u32 *)(uintptr_t)addr = value;
}

static void sq_store_f32(StoreQueues *sq, u32 addr, f32 value)
{
    u32 bits = *(u32 *)&value;

    sq_store(sq, addr, bits);
}

/* pref: the queue sends its whole 32-byte line to the line holding addr. */
static void sq_send(const StoreQueues *sq, u32 addr)
{
    u32 *dest = (u32 *)(uintptr_t)(addr & ~(SQ_LINE_SIZE - 1u));
    const u32 *src = sq->line[sq_index(addr)];
    u32 i;

    for (i = 0; i < SQ_LINE_WORDS; i++) {
        dest[i] = src[i];
    }
}

/* The queues as the vertex stream left them: each holds the block it sent last (the line 0x40 below the one it
 * fills next), and the queue of strip's own line also holds the stream's earlier stores below strip. */
static void sq_init(StoreQueues *sq, u32 strip)
{
    u32 first = strip & ~(SQ_LINE_SIZE - 1u);
    const u32 *older = (const u32 *)(uintptr_t)(first - 2u * SQ_LINE_SIZE);
    const u32 *previous = (const u32 *)(uintptr_t)(first - SQ_LINE_SIZE);
    const u32 *current = (const u32 *)(uintptr_t)first;
    u32 *own = sq->line[sq_index(first)];
    u32 *other = sq->line[sq_index(first) ^ 1u];
    u32 pending = (strip - first) >> 2;
    u32 i;

    for (i = 0; i < SQ_LINE_WORDS; i++) {
        own[i] = (i < pending) ? current[i] : older[i];
        other[i] = previous[i];
    }
}

/* The colour block: base colour, then a zero offset colour. */
static void sq_store_colour(StoreQueues *sq, u32 block, f32 alpha, f32 red, f32 green, f32 blue)
{
    sq_store_f32(sq, block, alpha);
    sq_store_f32(sq, block + 4u, red);
    sq_store_f32(sq, block + 8u, green);
    sq_store_f32(sq, block + 12u, blue);
    sq_store(sq, block + 16u, 0u);
    sq_store(sq, block + 20u, 0u);
    sq_store(sq, block + 24u, 0u);
    sq_store(sq, block + 28u, 0u);
}

static void put_u32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

static void put_f32(u32 addr, f32 value)
{
    *(f32 *)(uintptr_t)addr = value;
}

/* Emits a textured quad as a four-vertex TA strip at r14, with the same colour on every vertex.
 * xy4 holds x0, y0 .. x3, y3; rgb the colour; uvRect u0, v0, u1, v1. The blocks are written back to front
 * through the store queues; each vertex's colour half is the one colour block the queue keeps resending. */
void Lib_VtxEmitTexQuad(const f32 *xy4, const f32 *rgb, const f32 *uvRect, f32 z)
{
    u32 strip = sh4_r(14);
    u32 in_window = ((strip & 0xfc000000u) == 0xe0000000u) ? 1u : 0u;
    StoreQueues sq;
    f32 alpha;
    f32 red;
    f32 green;
    f32 blue;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    alpha = g_vtxAlpha;
    red = rgb[0];
    green = rgb[1];
    blue = rgb[2];
    sh4_fschg();

    u0 = uvRect[0];
    v0 = uvRect[1];
    u1 = uvRect[2];
    v1 = uvRect[3];

    x0 = xy4[0];
    y0 = xy4[1];
    x1 = xy4[2];
    y1 = xy4[3];
    x2 = xy4[4];
    y2 = xy4[5];
    x3 = xy4[6];
    y3 = xy4[7];
    sh4_fschg();

    if (in_window) {
        sq_init(&sq, strip);

        sq_store_colour(&sq, strip + 0xe0u, alpha, red, green, blue);
        sq_send(&sq, strip + 0xe0u);

        /* Vertex 3 (u1, v1) */
        sq_store(&sq, strip + 0xc0u, PVR_PCW_VERTEX_END);
        sq_store_f32(&sq, strip + 0xc4u, x3);
        sq_store_f32(&sq, strip + 0xc8u, y3);
        sq_store_f32(&sq, strip + 0xccu, z);
        sq_store_f32(&sq, strip + 0xd0u, u1);
        sq_store_f32(&sq, strip + 0xd4u, v1);
        sq_send(&sq, strip + 0xc0u);
        sq_send(&sq, strip + 0xa0u);

        /* Vertex 2 (u1, v0): z and u1 stay in the queue */
        sq_store(&sq, strip + 0x80u, PVR_PCW_VERTEX);
        sq_store_f32(&sq, strip + 0x84u, x2);
        sq_store_f32(&sq, strip + 0x88u, y2);
        sq_store_f32(&sq, strip + 0x94u, v0);
        sq_send(&sq, strip + 0x80u);
        sq_send(&sq, strip + 0x60u);

        /* Vertex 1 (u0, v1): z stays in the queue */
        sq_store(&sq, strip + 0x40u, PVR_PCW_VERTEX);
        sq_store_f32(&sq, strip + 0x44u, x1);
        sq_store_f32(&sq, strip + 0x48u, y1);
        sq_store_f32(&sq, strip + 0x50u, u0);
        sq_store_f32(&sq, strip + 0x54u, v1);
        sq_send(&sq, strip + 0x40u);
        sq_send(&sq, strip + 0x20u);

        /* Vertex 0 (u0, v0): z and u0 stay in the queue */
        sq_store(&sq, strip + 0x00u, PVR_PCW_VERTEX);
        sq_store_f32(&sq, strip + 0x04u, x0);
        sq_store_f32(&sq, strip + 0x08u, y0);
        sq_store_f32(&sq, strip + 0x14u, v0);
        sq_send(&sq, strip + 0x00u);
    } else {
        /* Plain memory: only the words stored */
        put_f32(strip + 0xe0u, alpha);
        put_f32(strip + 0xe4u, red);
        put_f32(strip + 0xe8u, green);
        put_f32(strip + 0xecu, blue);
        put_u32(strip + 0xf0u, 0u);
        put_u32(strip + 0xf4u, 0u);
        put_u32(strip + 0xf8u, 0u);
        put_u32(strip + 0xfcu, 0u);

        put_u32(strip + 0xc0u, PVR_PCW_VERTEX_END);
        put_f32(strip + 0xc4u, x3);
        put_f32(strip + 0xc8u, y3);
        put_f32(strip + 0xccu, z);
        put_f32(strip + 0xd0u, u1);
        put_f32(strip + 0xd4u, v1);

        put_u32(strip + 0x80u, PVR_PCW_VERTEX);
        put_f32(strip + 0x84u, x2);
        put_f32(strip + 0x88u, y2);
        put_f32(strip + 0x94u, v0);

        put_u32(strip + 0x40u, PVR_PCW_VERTEX);
        put_f32(strip + 0x44u, x1);
        put_f32(strip + 0x48u, y1);
        put_f32(strip + 0x50u, u0);
        put_f32(strip + 0x54u, v1);

        put_u32(strip + 0x00u, PVR_PCW_VERTEX);
        put_f32(strip + 0x04u, x0);
        put_f32(strip + 0x08u, y0);
        put_f32(strip + 0x14u, v0);
    }

    sh4_set_r(14, strip + 0x100u);
    sh4_set_fr(0, x0);
    sh4_set_fr(1, y0);
    sh4_set_fr(2, x1);
    sh4_set_fr(3, y1);
    sh4_set_fr(4, x2);
    sh4_set_fr(5, y2);
    sh4_set_fr(6, x3);
    sh4_set_fr(7, y3);
    sh4_set_fr(8, u0);
    sh4_set_fr(9, v0);
    sh4_set_fr(10, u1);
    sh4_set_fr(11, v1);
}
