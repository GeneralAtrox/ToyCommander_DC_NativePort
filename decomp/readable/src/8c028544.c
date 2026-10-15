#include "game.h"

/* Fills a vertex position with the given screen x, y and depth; the zero field is always 0.0f. */
void Menu_SetVertexPos(TaVertexPos *out, f32 x, f32 y, f32 z)
{
    out->zero = 0.0f;
    out->pos.x = x;
    out->pos.y = y;
    out->pos.z = z;
}
