#include "game.h"

/* Store-queue flush (pref) of the 32-byte line holding block_addr. When the line and the line two before it are
 * in the store-queue window, the queue still holds that older line: the bytes after the ones this call wrote, up
 * to the line's end, are sent from it. Bytes below block_addr are the stream's earlier stores and stay. */
static void sq_flush_line(u32 block_addr, u32 written_bytes)
{
    u32 line = block_addr & 0xffffffe0u;
    u32 i;

    if (line - 0xe0000040u >= 0x04000000u) {
        return;
    }
    for (i = block_addr - line + written_bytes; i < 32u; i++) {
        *(u8 *)(uintptr_t)(line + i) = *(const u8 *)(uintptr_t)(line - 0x40u + i);
    }
}

/* Writes the polygon header's control words into the TA block at r14 and moves r14 on by one block.
 * A textured header takes its TSP size bits and TCW from the texture. */
void Lib_PolyHeaderEmit(const PvrPolyHeader *header)
{
    u32 block_addr = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)block_addr;
    u32 pcw;
    u32 tsp;
    u32 r4;
    u32 r5;
    u32 r6;

    pcw = header->pcw;
    block[0] = pcw;
    block[1] = header->isp;
    tsp = header->tsp;
    if ((pcw & PVR_PCW_TEXTURE) == 0u) {
        block[2] = tsp;
        sq_flush_line(block_addr, 12u);
        r4 = (u32)(uintptr_t)header + 12u;
        r5 = block_addr + 8u;
        r6 = tsp;
    } else {
        const SpriteTexture *texture = header->texture;
        u32 tcw;

        tsp = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
        block[2] = tsp;
        tcw = texture->tcw;
        block[3] = tcw;
        sq_flush_line(block_addr, 16u);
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
