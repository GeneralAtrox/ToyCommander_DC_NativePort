#include "game.h"

/* Bit-exact float <-> word moves (fabs only touches the sign bit). */
static u32 f2u(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.f = x;
    return v.u;
}

static f32 u2f(u32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = x;
    return v.f;
}

static f32 f_abs(f32 x)
{
    return u2f(f2u(x) & 0x7fffffffu);
}

/* ---- The SH-4 store queues ----
 * A store into the window 0xe0000000..0xe3ffffff lands in RAM and also fills its byte of queue (address bit 5);
 * pref sends the queue to its 32-byte block: the bytes stored since, the rest from the block the queue held. */
enum {
    SQ_BYTE_HELD = 0,    /* the byte of the block the queue last held */
    SQ_BYTE_STORED = 1,  /* a byte stored by this function: value[] */
    SQ_BYTE_CALLEE = 2   /* a byte a callee stored at src[] */
};

typedef struct StoreQueue {
    u32 held;              /* window address of the block the queue holds, 0 = none */
    u8 state[32];
    u8 value[32];
    u32 src[32];
} StoreQueue;

static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

static void sq_clear(StoreQueue *queue)
{
    u32 i;
    for (i = 0; i < 32u; i++) {
        queue->state[i] = SQ_BYTE_HELD;
    }
}

/* The queue of block addr now holds that block. */
static void sq_hold(StoreQueue *queues, u32 addr)
{
    StoreQueue *queue;
    if (!sq_in_window(addr)) {
        return;
    }
    queue = &queues[(addr >> 5) & 1u];
    queue->held = addr & ~0x1fu;
    sq_clear(queue);
}

static void sq_note_store(StoreQueue *queues, u32 addr, const void *data, u32 size);

static void sq_init(StoreQueue *queues, u32 write_ptr)
{
    u32 block = write_ptr & ~0x1fu;
    queues[0].held = 0;
    queues[1].held = 0;
    sq_clear(&queues[0]);
    sq_clear(&queues[1]);
    if (sq_in_window(block)) {
        sq_hold(queues, block - 0x40u);
        sq_hold(queues, block - 0x20u);
        /* The bytes of the line below the write pointer are the stream's earlier stores. */
        sq_note_store(queues, block, (const u8 *)(uintptr_t)block, write_ptr - block);
    }
}

/* Records a store of size bytes at addr (already written to memory). */
static void sq_note_store(StoreQueue *queues, u32 addr, const void *data, u32 size)
{
    const u8 *bytes = (const u8 *)data;
    u32 i;
    for (i = 0; i < size; i++) {
        u32 a = addr + i;
        if (sq_in_window(a)) {
            StoreQueue *queue = &queues[(a >> 5) & 1u];
            queue->state[a & 31u] = SQ_BYTE_STORED;
            queue->value[a & 31u] = bytes[i];
        }
    }
}

/* Lib_VtxLerpTexAttr stores u/v and the colours of the vertex at out. */
static int lerp_stored(u32 offset)
{
    return (offset >= 0x10u && offset < 0x18u) || (offset >= 0x24u && offset < 0x30u) ||
           (offset >= 0x34u && offset < 0x40u);
}

static void sq_note_lerp(StoreQueue *queues, u32 out)
{
    u32 j;
    for (j = 0; j < 0x40u; j++) {
        u32 a = out + j;
        if (lerp_stored(j) && sq_in_window(a)) {
            StoreQueue *queue = &queues[(a >> 5) & 1u];
            queue->state[a & 31u] = SQ_BYTE_CALLEE;
            queue->src[a & 31u] = a;
        }
    }
}

/* The write pointer moved from before to after: the queues passed over hold their blocks. */
static void sq_moved(StoreQueue *queues, u32 before, u32 after)
{
    u32 block;
    if (!sq_in_window(before) || after <= before || after - before > 0x1000u) {
        return;
    }
    for (block = before & ~0x1fu; block < after; block += 0x20u) {
        sq_hold(queues, block);
    }
}

static int sq_same_ram(u32 a, u32 b)
{
    return ((a ^ b) & 0x00ffffffu) == 0;
}

/* pref: sends the queue of addr's block to it. */
static void sq_send(StoreQueue *queues, u32 addr)
{
    StoreQueue *queue;
    u8 out[32];
    u8 write[32];
    u8 *dst;
    u32 to;
    u32 from;
    u32 j;
    if (!sq_in_window(addr)) {
        return;
    }
    queue = &queues[(addr >> 5) & 1u];
    to = addr & ~0x1fu;
    from = queue->held ? queue->held : to;
    dst = (u8 *)(uintptr_t)to;
    for (j = 0; j < 32u; j++) {
        out[j] = 0;
        write[j] = 0;
        if (queue->state[j] == SQ_BYTE_STORED) {
            out[j] = queue->value[j];
            write[j] = 1;
        } else if (queue->state[j] == SQ_BYTE_CALLEE) {
            if (!sq_same_ram(queue->src[j], to + j)) {
                out[j] = *(const u8 *)(uintptr_t)queue->src[j];
                write[j] = 1;
            }
        } else if (!sq_same_ram(from, to)) {
            out[j] = *(const u8 *)(uintptr_t)(from + j);
            write[j] = 1;
        }
    }
    for (j = 0; j < 32u; j++) {
        if (write[j]) {
            dst[j] = out[j];
        }
    }
    queue->held = to;
    sq_clear(queue);
}

static void store_f32(StoreQueue *queues, f32 *field, f32 value)
{
    *field = value;
    sq_note_store(queues, (u32)(uintptr_t)field, &value, 4u);
}

static void store_u32(StoreQueue *queues, u32 *field, u32 value)
{
    *field = value;
    sq_note_store(queues, (u32)(uintptr_t)field, &value, 4u);
}

/* Clips the edge from fromPos to the point at attrB against the near plane, writes the clipped TA vertex at the
 * write pointer r14 (through the store queues) with its attributes lerped between toPos and attrA, then starts
 * the next vertex (PVR_PCW_VERTEX, base alpha g_vtxAlpha) and advances r14 past both blocks. */
void Lib_ClipStripTexNearHit(u32 fromPos, u32 toPos, u32 attrB, u32 attrA)
{
    const Vec3 *from = (const Vec3 *)(uintptr_t)fromPos;
    const Vec3 *to = (const Vec3 *)(uintptr_t)attrB;
    const LibClipTexAttr *attr_a = (const LibClipTexAttr *)(uintptr_t)toPos;
    const LibClipTexAttr *attr_b = (const LibClipTexAttr *)(uintptr_t)attrA;
    u32 saved_r13 = sh4_r(13);
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    StoreQueue queues[2];
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 dx;
    f32 s;
    f32 y_to;
    f32 z_to;
    f32 y_lerp;
    f32 z_lerp;

    sq_init(queues, vtx_addr);

    dx = from->x - to->x;
    if (f_abs(dx) > 1e-6f) {
        s = (from->x - near_z) / dx;
    } else {
        s = 1.0f;
    }

    /* The clip-space near plane and inverse depth are stored before the lerp inputs are read. */
    store_u32(queues, &vtx->pcw, f2u(near_z));
    store_f32(queues, &vtx->z, inv_near_z);

    y_to = to->y * to->x;
    z_to = to->z * to->x;
    y_lerp = sh4_fmac(s, y_to - from->y, from->y);
    store_f32(queues, &vtx->x, y_lerp * inv_near_z);
    z_lerp = sh4_fmac(s, z_to - from->z, from->z);
    store_f32(queues, &vtx->y, z_lerp * inv_near_z);

    sh4_set_r(13, vtx_addr);
    sq_note_lerp(queues, vtx_addr);
    Lib_VtxLerpTexAttr(vtx, attr_a, attr_b, s);
    sq_moved(queues, vtx_addr, sh4_r(14));

    vtx_addr = sh4_r(14);
    vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    store_u32(queues, &vtx->pcw, PVR_PCW_VERTEX);
    sq_send(queues, vtx_addr);

    store_f32(queues, &vtx->base_a, g_vtxAlpha);
    sq_send(queues, vtx_addr + PVR_VERTEX_SIZE);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, vtx_addr + 2u * PVR_VERTEX_SIZE);
}
