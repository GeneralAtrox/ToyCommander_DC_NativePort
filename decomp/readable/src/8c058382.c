#include "game.h"

/* Writes one vertex (position and colour) into the 32-byte store-queue block at r14 and advances r14 to the
 * next block. The words the vertex does not write keep the queue's old contents: when the block is in the
 * store-queue window, the words 0x10, 0x14 and 0x1c are copied from the block sent before it. */
void Draw_PutLineVertex(const ScreenPoint *pt, u32 color)
{
    u32 block;
    u32 *vertex;
    const u32 *previous;
    const u32 *point;
    u32 x;
    u32 y;
    u32 w;
    u32 line_offset;

    block = sh4_r(14);
    sh4_set_r(14, block + 0x20u);
    vertex = (u32 *)(uintptr_t)block;
    vertex[6] = color;
    point = (const u32 *)pt;
    x = point[1];
    y = point[2];
    w = point[3];
    vertex[3] = w;
    vertex[2] = y;
    vertex[1] = x;
    vertex[0] = 0xe0000000u;
    if ((block >> 26) == 0x38u) {
        /* the pref sends only the 32-byte line holding the block: words past its end are not sent */
        line_offset = block & 0x1fu;
        previous = (const u32 *)(uintptr_t)(block - 0x40u);
        if (line_offset + 0x10u < 0x20u) {
            vertex[4] = previous[4];
        }
        if (line_offset + 0x14u < 0x20u) {
            vertex[5] = previous[5];
        }
        if (line_offset + 0x1cu < 0x20u) {
            vertex[7] = previous[7];
        }
    }
}
