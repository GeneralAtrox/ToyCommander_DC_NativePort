#include "game.h"

/* Componentwise product: out = a * b. Reads both inputs before writing, so out may alias a or b. */
Vec2 *Vec2_Mul(Vec2 *out, const Vec2 *a, const Vec2 *b)
{
    f32 x = a->x * b->x;
    f32 y = a->y * b->y;

    out->x = x;
    out->y = y;
    return out;
}
