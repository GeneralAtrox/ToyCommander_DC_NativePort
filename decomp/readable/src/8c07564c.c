#include "game.h"

/* Store-queue model: a store into the 0xe0000000.. window lands in RAM and marks its bytes in the queue; a pref
 * sends the queue to its RAM block, the marked bytes from the queue and the rest from the block it last held. */
typedef struct SqQueues {
    u32 from[2];             /* RAM block each queue last held (0: none) */
    u32 marked[2];           /* bytes stored into each queue since its last pref */
    u8 bytes[2][32];
} SqQueues;

static int sq_in(u32 a)
{
    return a - 0xe0000000u < 0x04000000u;
}

/* The RAM block a store-queue address maps to (0x8c000000 = 0xe0000000 ^ MEM_COPY_SQ_XOR). */
static u32 sq_block_of(u32 a)
{
    return (a & 0x00ffffe0u) | (0xe0000000u ^ MEM_COPY_SQ_XOR);
}

static void sq_held(SqQueues *q, u32 b)
{
    u32 k;
    if (!sq_in(b))
        return;
    k = (b >> 5) & 1u;
    q->from[k] = sq_block_of(b);
    q->marked[k] = 0;
}

static void sq_put(SqQueues *q, u32 a, u32 n, u32 v);

static void sq_start(SqQueues *q, u32 p)
{
    q->from[0] = 0;
    q->from[1] = 0;
    q->marked[0] = 0;
    q->marked[1] = 0;
    u32 line = p & 0xffffffe0u;
    u32 j;
    if (!sq_in(line))
        return;
    sq_held(q, line - 0x40u);
    sq_held(q, line - 0x20u);
    /* inside a line: its queue still holds the stream's earlier stores below p */
    for (j = line; j < p; j++)
        sq_put(q, j, 1u, *(u8 *)(uintptr_t)(sq_block_of(j) + (j & 31u)));
}

static void sq_put(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    for (i = 0; i < n; i++) {
        u32 b = a + i;
        u32 k = (b >> 5) & 1u;
        if (sq_in(b)) {
            q->marked[k] |= 1u << (b & 31u);
            q->bytes[k][b & 31u] = (u8)(v >> (8u * i));
        }
    }
}

static void sq_store32(SqQueues *q, u32 a, u32 v)
{
    *(u32 *)(uintptr_t)a = v;
    sq_put(q, a, 4u, v);
}

static void sq_pref(SqQueues *q, u32 a)
{
    u8 block[32];
    u32 k, to, from, j;
    if (!sq_in(a))
        return;
    k = (a >> 5) & 1u;
    to = sq_block_of(a);
    from = q->from[k] ? q->from[k] : to;
    for (j = 0; j < 32u; j++) {
        if ((q->marked[k] >> j) & 1u)
            block[j] = q->bytes[k][j];
        else if (from != to)
            block[j] = *(u8 *)(uintptr_t)(from + j);
        else
            block[j] = 0;
    }
    for (j = 0; j < 32u; j++) {
        /* bytes neither stored nor copied from another block stay as they are */
        if (((q->marked[k] >> j) & 1u) || from != to)
            *(u8 *)(uintptr_t)(to + j) = block[j];
    }
    q->from[k] = to;
    q->marked[k] = 0;
}

/* The stores a call made through the window moved the write address from start to end: those blocks are held. */
static void sq_moved(SqQueues *q, u32 start, u32 end)
{
    u32 b;
    if (!sq_in(start) || end <= start || end - start > 0x1000u)
        return;
    for (b = start & 0xffffffe0u; b < end; b += 0x20u)
        sq_held(q, b);
}

/* Mem_CopyBlocks32 with the store-queue bookkeeping around it. */
static void copy_blocks(SqQueues *q, u32 dst, u32 src, u32 count)
{
    u32 before = sh4_r(14);
    Mem_CopyBlocks32((void *)(uintptr_t)dst, (const void *)(uintptr_t)src, count);
    sq_moved(q, before, sh4_r(14));
}

/* Writes the volume header (g_libModVolHeader) as one polygon at dst: its control words, then the texture words
 * (the texture's TSP size and TCW) when the texture bit is set. */
static void sq_store_header(SqQueues *q, u32 dst)
{
    sq_store32(q, dst, g_libModVolHeader.pcw);
    sq_store32(q, dst + 4u, g_libModVolHeader.isp);
    if (g_libModVolHeader.pcw & PVR_PCW_TEXTURE) {
        sq_store32(q, dst + 8u, (g_libModVolHeader.tsp & ~LIB_PVR_TSP_SIZE_MASK) | g_libModVolHeader.texture->tsp_size);
        sq_store32(q, dst + 12u, g_libModVolHeader.texture->tcw);
    } else {
        sq_store32(q, dst + 8u, g_libModVolHeader.tsp);
    }
}

/* Ends a modifier volume: its last two triangles move up one block, the header goes in front of them as the last
 * polygon and, when the translucent modifier list is in use, the volume is also copied into the opaque list. */
void Lib_ModVolEnd(void)
{
    SqQueues sq;
    u32 saved_r10 = sh4_r(10);
    u32 saved_r11 = sh4_r(11);
    u32 saved_r12 = sh4_r(12);
    u32 saved_r13 = sh4_r(13);
    u32 cursor;
    u32 blocks;
    u32 body_bytes;
    u32 *list_field;

    sq_start(&sq, sh4_r(14));
    cursor = sh4_r(14);

    sh4_set_r(10, (u32)(uintptr_t)Mem_CopyBlocks32);
    copy_blocks(&sq, cursor, cursor - 32u, 1u);
    cursor = sh4_r(14);
    copy_blocks(&sq, cursor - 32u, cursor - 64u, 1u);
    cursor = sh4_r(14) - 64u;

    g_libModVolHeader.pcw |= LIB_MODVOL_PCW_LAST;
    g_libModVolHeader.isp = (g_libModVolHeader.isp & ~LIB_MODVOL_ISP_MODE_MASK) | LIB_MODVOL_ISP_INSIDE_LAST;
    sq_store_header(&sq, cursor);
    sq_pref(&sq, cursor);
    cursor += 96u;

    if (g_listPtrs.trans_mod != 0) {
        blocks = cursor - g_libModVolTransStart;
        if ((s32)blocks < 0)
            blocks += 31u;
        blocks = (u32)((s32)blocks >> 5);
        blocks -= LIB_MODVOL_TAIL_BLOCKS;

        list_field = g_curListPtr;
        sq_store32(&sq, (u32)(uintptr_t)list_field, cursor);
        cursor = g_listPtrs.opaque_mod;
        g_curListPtr = &g_listPtrs.opaque_mod;

        sh4_set_r(11, (u32)(uintptr_t)&g_libModVolHeader);
        sh4_set_r(12, (u32)(uintptr_t)&g_libModVolTransStart);
        sh4_set_r(13, blocks);
        sh4_set_r(14, cursor);
        copy_blocks(&sq, cursor, g_libModVolTransStart, blocks);
        cursor = sh4_r(14);

        body_bytes = blocks << 5;
        cursor += body_bytes;

        g_libModVolHeader.pcw &= ~PVR_PCW_LIST_TRANSLUCENT;
        sq_store_header(&sq, cursor);
        sq_pref(&sq, cursor);

        cursor += 32u;
        sh4_set_r(13, body_bytes);
        sh4_set_r(14, cursor);
        copy_blocks(&sq, cursor, g_libModVolTransStart + body_bytes + 32u, 2u);
        cursor = sh4_r(14) + 64u;
    }

    sh4_set_r(10, saved_r10);
    sh4_set_r(11, saved_r11);
    sh4_set_r(12, saved_r12);
    sh4_set_r(13, saved_r13);
    sh4_set_r(14, cursor);
}
