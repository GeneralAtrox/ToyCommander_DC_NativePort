#include "game.h"

/* Gives word `index` of the record at base the queue's old contents (the block sent 0x40 bytes earlier). Only
 * the 32-byte line the pref at base sends is touched: the block ends at that line's end. */
static void keep_queue_word(u32 base, u32 index)
{
    u32 *vertex = (u32 *)(uintptr_t)base;
    const u32 *previous = (const u32 *)(uintptr_t)(base - 0x40);
    u32 line_end = (base & ~0x1fu) + 0x20;

    if (base + index * 4 >= line_end) {
        return;
    }
    vertex[index] = previous[index];
}

/* Writes one vertex record (pcw, position, colour) at r14 and advances r14 past it. In the store-queue window
 * the words the record leaves unwritten keep the queue's old contents. */
void PvrVertex_WriteColor(const TaVertexPos *v, u32 argb, u32 pcw)
{
    u32 base;
    u32 *vertex;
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

    /* Store-queue window: words 4, 5 and 7 were not stored above. */
    if ((base & 0xfc000000u) == 0xe0000000u) {
        keep_queue_word(base, 4);
        keep_queue_word(base, 5);
        keep_queue_word(base, 7);
    }
}
