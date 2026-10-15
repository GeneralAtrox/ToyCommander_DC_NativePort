#include "game.h"

/* Appends one line vertex to the vertex buffer at r14 and advances r14 past it. A vertex is 0x20 bytes: the
 * control word 0xe0000000, the screen x and y, the w word (the inverse depth bits), then the colour at 0x18. */
void Draw_PutLineVertex(const ScreenPoint *pt, u32 color)
{
    u32 bufferAddr;
    u32 *vertex;
    u32 x_bits;
    u32 y_bits;
    u32 w_bits;

    bufferAddr = sh4_r(14);
    sh4_set_r(14, bufferAddr + 0x20u);
    vertex = (u32 *)(uintptr_t)bufferAddr;

    vertex[6] = color;
    x_bits = *(const u32 *)&pt->x;
    y_bits = *(const u32 *)&pt->y;
    w_bits = pt->w.bits;
    vertex[3] = w_bits;
    vertex[2] = y_bits;
    vertex[1] = x_bits;
    vertex[0] = 0xe0000000u;
}
