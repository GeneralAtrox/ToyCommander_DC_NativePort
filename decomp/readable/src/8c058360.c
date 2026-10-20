#include "game.h"

/* Writes one vertex record to the store-queue block at r14 (position, then colour words) and advances r14
 * past it. The words the record leaves unwritten are copied from the block sent 0x40 bytes earlier. */
void PvrVertex_WriteColor(const TaVertexPos *v, u32 argb, u32 pcw)
{
    u32 base;
    u32 *vertex;
    u32 *previous;
    const u32 *pos;
    u32 x;
    u32 y;
    u32 z;

    base = sh4_r(14);
    vertex = (u32 *)(uintptr_t)base;
    sh4_set_r(14, base + 0x20);

    vertex[6] = argb;

    /* The position is read as its three raw words before any of them is stored. */
    pos = (const u32 *)(const void *)&v->pos;
    x = pos[0];
    y = pos[1];
    z = pos[2];

    vertex[3] = z;
    vertex[2] = y;
    vertex[1] = x;
    vertex[0] = pcw;

    /* Store-queue window: words 4, 5 and 7 were not stored above, so they keep the previous block's contents. */
    if ((base & 0xfc000000u) == 0xe0000000u) {
        previous = vertex - 16;
        vertex[4] = previous[4];
        vertex[5] = previous[5];
        vertex[7] = previous[7];
    }
}
