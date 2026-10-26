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

/* Writes a modifier triangle into the TA stream at r14: the tag word, then the three vertex
 * positions (a, b, c) at offsets 4, 0x10 and 0x1c. Advances r14 by two vertex slots. */
void Pvr_EmitModifierTriangle(const TaVertexPos *a, const TaVertexPos *b, const TaVertexPos *c)
{
    u32 block_addr = sh4_r(14);
    u32 *tag = (u32 *)(uintptr_t)block_addr;
    Vec3 *a_dst = (Vec3 *)(uintptr_t)(block_addr + 0x04u);
    Vec3 *b_dst = (Vec3 *)(uintptr_t)(block_addr + 0x10u);
    Vec3 *c_dst = (Vec3 *)(uintptr_t)(block_addr + 0x1cu);

    sh4_set_r(14, block_addr + 2u * PVR_VERTEX_SIZE);

    *c_dst = c->pos;
    /* The block at +0x20 is sent here; only c's words there were stored so far. */
    sq_send_block(block_addr + 0x20u, block_addr + 0x1cu, 0x0cu);
    *b_dst = b->pos;
    *a_dst = a->pos;
    *tag = PVR_PCW_VERTEX_END;
    sq_send_block(block_addr, block_addr, PVR_VERTEX_SIZE);
}
