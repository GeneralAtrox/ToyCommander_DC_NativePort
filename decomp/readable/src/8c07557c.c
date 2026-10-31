#include "game.h"

/* Store-queue flush for the block at block_addr: a block in the store-queue window is sent with the words from
 * first_word on taken from the block sent 0x40 bytes earlier, since the words not written this call still hold
 * that old data. Other addresses are left alone. */
static void sq_send_fill(u32 block_addr, u32 first_word)
{
    u32 i;

    if ((block_addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    for (i = first_word; i < 8u; i++) {
        *(u32 *)(uintptr_t)(block_addr + i * 4u) = *(u32 *)(uintptr_t)(block_addr - 0x40u + i * 4u);
    }
}

/* Writes the polygon header's control words into the TA block at r14 and moves r14 on by one block.
 * A textured header takes its TSP size bits and TCW from the texture. */
void Lib_PolyHeaderEmit(const PvrPolyHeader *header)
{
    u32 block_addr;
    u32 *block;
    u32 tsp;

    block_addr = sh4_r(14);
    block = (u32 *)(uintptr_t)block_addr;
    block[0] = header->pcw;
    block[1] = header->isp;
    tsp = header->tsp;
    if ((header->pcw & PVR_PCW_TEXTURE) == 0u) {
        block[2] = tsp;
        sq_send_fill(block_addr, 3u);
    } else {
        const SpriteTexture *texture = header->texture;

        tsp = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
        block[2] = tsp;
        block[3] = texture->tcw;
        sq_send_fill(block_addr, 4u);
    }
    sh4_set_r(14, block_addr + LIB_TA_BLOCK_BYTES);
}
