#include "game.h"

/* Writes one coloured TA vertex (parameter control word, x, y, z, base colour) to the 32-byte block r14 points
 * at, advances r14 past it and sends the block (pref: r14 may point into the store queue). */
void PvrVertex_WriteColor(const TaVertexPos *v, u32 argb, u32 pcw)
{
    u32 block_addr = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)block_addr;
    const u32 *pos = (const u32 *)&v->pos;

    sh4_set_r(14, block_addr + 0x20);

    block[6] = argb;
    block[3] = pos[2];
    block[2] = pos[1];
    block[1] = pos[0];
    block[0] = pcw;

    /* Store queue: the words never stored keep the queue's contents from the block sent 0x40 bytes earlier. */
    if ((block_addr & 0xfc000000u) == 0xe0000000u) {
        const u32 *previous = block - 0x10;
        block[4] = previous[4];
        block[5] = previous[5];
        block[7] = previous[7];
    }
}
