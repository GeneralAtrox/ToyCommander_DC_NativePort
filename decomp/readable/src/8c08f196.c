#include "game.h"

/* Writes one coloured vertex (position and ARGB colour) through the PVR vertex writer. */
void Lib_DrawColorVertex(u32 argb, f32 x, f32 y, f32 z)
{
    TaVertexPos vertex;
    u32 pcw;

    pcw = 0xe0000000u;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;

    /* PvrVertex_WriteColor reads r14 as runtime state: keep the caller's value */
    sh4_set_r(14, sh4_r(14));
    PvrVertex_WriteColor(&vertex, argb, pcw);
}
