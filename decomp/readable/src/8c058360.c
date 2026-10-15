#include "game.h"

/* Pushes the colour and the vertex position into a 0x20-byte block below the
 * current r14 frame, for the PVR vertex writer to read back. */
void PvrVertex_WriteColor(const TaVertexPos *v, u32 argb, u32 pcw)
{
    u32 frame;
    u32 *block;
    u32 x;
    u32 y;
    u32 z;

    frame = sh4_r(14) + 0x20;
    sh4_set_r(14, frame);

    block = (u32 *)(uintptr_t)frame;
    block[-2] = argb;

    x = *(const u32 *)&v->pos.x;
    y = *(const u32 *)&v->pos.y;
    z = *(const u32 *)&v->pos.z;

    block[-5] = z;
    block[-6] = y;
    block[-7] = x;
    block[-8] = pcw;
}
