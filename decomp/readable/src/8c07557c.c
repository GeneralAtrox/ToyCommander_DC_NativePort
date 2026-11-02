#include "game.h"

/* Writes a polygon header (PCW, ISP and TSP words, plus the TCW of a textured polygon with the texture's size bits
 * in the TSP word) to the TA list at r14 and moves r14 on by one TA block. */
void Lib_PolyHeaderEmit(const PvrPolyHeader *header)
{
    u32 listAddr = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)listAddr;
    u32 pcw = header->pcw;
    u32 tsp = header->tsp;
    u32 lastAddr;
    u32 lastWord;
    u32 nextIn;
    u32 written;

    block[0] = pcw;
    block[1] = header->isp;
    if (pcw & PVR_PCW_TEXTURE) {
        const SpriteTexture *texture = header->texture;

        block[2] = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
        lastWord = texture->tcw;
        block[3] = lastWord;
        lastAddr = listAddr + 12u;
        nextIn = (u32)(uintptr_t)&texture->tcw;
        written = 16u;
    } else {
        lastWord = tsp;
        block[2] = lastWord;
        lastAddr = listAddr + 8u;
        nextIn = (u32)(uintptr_t)&header->texture;
        written = 12u;
    }

    /* In the store-queue window the pref sends the whole 32-byte queue: the bytes not stored come from the block
     * the queue held before, two blocks back. */
    if (listAddr - 0xe0000000u < 0x04000000u) {
        u32 blockStart = listAddr & ~(u32)(LIB_TA_BLOCK_BYTES - 1);
        u8 *dst = (u8 *)(uintptr_t)blockStart;
        const u8 *src = (const u8 *)(uintptr_t)(blockStart - 2u * LIB_TA_BLOCK_BYTES);
        u32 offset = listAddr - blockStart;
        u32 i;

        for (i = 0; i < LIB_TA_BLOCK_BYTES; i++) {
            if (i < offset || i >= offset + written)
                dst[i] = src[i];
        }
    }

    sh4_set_r(4, nextIn);
    sh4_set_r(5, lastAddr);
    sh4_set_r(6, lastWord);
    sh4_set_r(7, pcw);
    sh4_set_r(14, listAddr + LIB_TA_BLOCK_BYTES);
}
