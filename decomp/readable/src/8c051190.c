#include "game.h"

/* Stores a vertex position: zero word first, then screen x, y and depth. */
void TaVertex_SetPos(TaVertexPos *out, f32 x, f32 y, f32 z)
{
    out->zero = 0.0f;
    out->pos.x = x;
    out->pos.y = y;
    out->pos.z = z;
}
