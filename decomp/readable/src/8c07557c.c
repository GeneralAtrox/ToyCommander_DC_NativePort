#include "game.h"

/* Store-queue flush for the TA block at block_addr. When the block and the block before it are in the store-queue
 * window, the words from first_word on were not written by this call: they keep the block before them. */
static void sq_fill_unwritten(u32 block_addr, u32 first_word)
{
    u32 line = block_addr & 0xffffffe0u;
    u32 i;

    if (line - 0xe0000040u >= 0x04000000u) {
        return;
    }
    for (i = first_word; i < 8u; i++) {
        *(u32 *)(uintptr_t)(line + i * 4u) = *(u32 *)(uintptr_t)(line - 0x40u + i * 4u);
    }
}

/* Writes the polygon header's control words into the TA block at r14 and moves r14 on by one block.
 * A textured header takes its TSP size bits and TCW from the texture. */
void Lib_PolyHeaderEmit(const PvrPolyHeader *header)
{
    u32 block_addr = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)block_addr;
    u32 header_addr = (u32)(uintptr_t)header;
    u32 pcw = header->pcw;
    u32 tsp = header->tsp;
    u32 r4;
    u32 r5;
    u32 r6;

    block[0] = pcw;
    block[1] = header->isp;
    if ((pcw & PVR_PCW_TEXTURE) == 0u) {
        block[2] = tsp;
        sq_fill_unwritten(block_addr, 3u);
        r4 = header_addr + 12u;
        r5 = block_addr + 8u;
        r6 = tsp;
    } else {
        const SpriteTexture *texture = header->texture;
        u32 tcw = texture->tcw;

        tsp = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
        block[2] = tsp;
        block[3] = tcw;
        sq_fill_unwritten(block_addr, 4u);
        r4 = (u32)(uintptr_t)texture + 4u;
        r5 = block_addr + 12u;
        r6 = tcw;
    }
    sh4_set_r(4, r4);
    sh4_set_r(5, r5);
    sh4_set_r(6, r6);
    sh4_set_r(7, pcw);
    sh4_set_r(14, block_addr + LIB_TA_BLOCK_BYTES);
}
