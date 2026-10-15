#include "game.h"

/* Fills a TaVertexPos: zero w component, then the screen-space position x, y, z. */
void Lib_TaPosSet(TaVertexPos *out, f32 x, f32 y, f32 z)
{
    out->zero = 0.0f;
    out->pos.x = x;
    out->pos.y = y;
    out->pos.z = z;
}
