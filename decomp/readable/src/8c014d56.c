#include "game.h"

/* Sends the end-of-strip vertex: the position with its depth field left at zero, and the colour. */
void PvrVertex_SendColorEnd(f32 x, f32 y, f32 z, u32 argb)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, 0xf0000000u);
}
