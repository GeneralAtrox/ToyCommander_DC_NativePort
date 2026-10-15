#include "game.h"

/* Writes one colour-only TA vertex that ends a strip: a position at (x, y, z) with the given ARGB colour. */
void Lib_DrawColorVertexEnd(u32 argb, f32 x, f32 y, f32 z)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, PVR_PCW_VERTEX_END);
}
