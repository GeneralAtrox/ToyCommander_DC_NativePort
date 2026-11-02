#include "game.h"

/* Store-queue send of the 32-byte block holding addr. Words outside the stored range
 * [stored_lo, stored_lo + stored_len) were not written by the caller since the last send, so
 * the queue fills them with the value from the block 0x40 bytes earlier. Only addresses in the
 * store-queue window (0xe0000000..0xe3ffffff) are affected. */
static void sq_send_block(u32 addr, u32 stored_lo, u32 stored_len)
{
    u32 block;
    u32 offset;
    u32 word;

    if ((addr >> 26) != 0x38u) {
        return;
    }
    block = addr & 0xffffffe0u;
    for (offset = 0; offset < 32u; offset += 4u) {
        word = block + offset;
        if ((word - stored_lo) >= stored_len) {
            *(u32 *)(uintptr_t)word = *(u32 *)(uintptr_t)(word - 0x40u);
        }
    }
}

/* Store-queue send of the line holding start, where [start, end) was stored since the queue last
 * sent. Words from start on are kept as stored; the words below start are the stream's earlier
 * stores and are kept too, unless a later store went to the same queue slot (the word 0x40 bytes
 * further, inside [start, end)): the queue then sends that value. */
static void sq_send_first_line(u32 start, u32 end)
{
    u32 word;
    u32 alias;

    if ((start >> 26) != 0x38u) {
        return;
    }
    for (word = start & 0xffffffe0u; word < start; word += 4u) {
        alias = word + 0x40u;
        if (alias >= start && alias < end) {
            *(u32 *)(uintptr_t)word = *(u32 *)(uintptr_t)alias;
        }
    }
}

/* Writes a modifier triangle into the TA stream at r14: the tag word, then the three vertex
 * positions (a, b, c) at offsets 4, 0x10 and 0x1c. Advances r14 by two vertex slots. */
void Pvr_EmitModifierTriangle(const TaVertexPos *a, const TaVertexPos *b, const TaVertexPos *c)
{
    u32 block_addr = sh4_r(14);
    u32 *words = (u32 *)(uintptr_t)block_addr;
    const u32 *src;
    u32 x;
    u32 y;
    u32 z;

    sh4_set_r(14, block_addr + 2u * PVR_VERTEX_SIZE);

    /* Positions are copied as raw words, all three read before any is stored. */
    src = (const u32 *)&c->pos;
    x = src[0];
    y = src[1];
    z = src[2];
    words[9] = z;
    words[8] = y;
    /* The block at +0x20 is sent here; only c's y and z were stored in it so far. */
    sq_send_block(block_addr + 0x20u, block_addr + 0x20u, 8u);
    words[7] = x;

    src = (const u32 *)&b->pos;
    x = src[0];
    y = src[1];
    z = src[2];
    words[6] = z;
    words[5] = y;
    words[4] = x;

    src = (const u32 *)&a->pos;
    x = src[0];
    y = src[1];
    z = src[2];
    words[3] = z;
    words[2] = y;
    words[1] = x;

    words[0] = PVR_PCW_VERTEX_END;
    sq_send_first_line(block_addr, block_addr + 0x28u);
}
