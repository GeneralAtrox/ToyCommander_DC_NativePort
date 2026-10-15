#include "game.h"

/* Sends the colour of a strip's last vertex: the vertex position is x, y, z (zero is the unused leading word). */
void PvrVertex_SendColorEndCopy(f32 x, f32 y, f32 z, u32 argb)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, PVR_PCW_VERTEX_END);
}
