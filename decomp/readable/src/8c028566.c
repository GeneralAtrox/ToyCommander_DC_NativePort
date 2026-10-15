#include "game.h"

/* Sends a colour-only vertex at (x, y, z): builds the TaVertexPos and its argb word in a local frame, then
 * hands the vertex to PvrVertex_WriteColor with the default PCW. */
void PvrVertex_SendColorCopy(f32 x, f32 y, f32 z, u32 argb)
{
    struct {
        u32 argb;
        TaVertexPos vertex;
    } frame;

    frame.argb = argb;
    frame.vertex.zero = 0.0f;
    frame.vertex.pos.x = x;
    frame.vertex.pos.y = y;
    frame.vertex.pos.z = z;
    PvrVertex_WriteColor(&frame.vertex, argb, 0xe0000000u);
}
