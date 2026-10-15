#include "game.h"

/* out = a - b, component by component. All four inputs are read before out is written, so out may alias a or b. */
Vec2 *Vec2_Sub(Vec2 *out, const Vec2 *a, const Vec2 *b)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 bx = b->x;
    f32 by = b->y;

    out->x = ax - bx;
    out->y = ay - by;
    return out;
}
