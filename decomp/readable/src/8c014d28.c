#include "game.h"

/* Sends a coloured vertex: its position, then the colour with the default packed colour control word. */
void PvrVertex_SendColor(f32 x, f32 y, f32 z, u32 argb)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, 0xe0000000u);
}
