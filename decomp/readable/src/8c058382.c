#include "game.h"

/* Writes one end-of-strip line vertex (x, y, 1/z, colour) at the vertex output pointer kept in r14 and
 * advances it by one 32-byte vertex. */
void Draw_PutLineVertex(const ScreenPoint *pt, u32 color)
{
    u32 out = sh4_r(14);
    u32 *vertex = (u32 *)(uintptr_t)out;
    const u32 *coords = (const u32 *)&pt->x;

    sh4_set_r(14, out + 0x20u);
    vertex[6] = color;
    vertex[3] = coords[2];
    vertex[2] = coords[1];
    vertex[1] = coords[0];
    vertex[0] = 0xe0000000u; /* vertex parameter, end of strip */

    /* In the store-queue window the words not written here are still the queue's old contents, the vertex
     * sent 0x40 bytes earlier. */
    if ((out >> 26) == 0x38u) {
        const u32 *previous = vertex - 0x10;
        vertex[4] = previous[4];
        vertex[5] = previous[5];
        vertex[7] = previous[7];
    }
}
