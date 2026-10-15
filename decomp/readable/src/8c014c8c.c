#include "game.h"

/* Stores x and y into out and returns out. */
Vec2 *Vec2_Set(Vec2 *out, f32 x, f32 y)
{
    out->x = x;
    out->y = y;
    return out;
}
