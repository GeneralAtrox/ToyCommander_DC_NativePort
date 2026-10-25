#include "game.h"

Vec2 *Vec2_Rotate(Vec2 *out, const Vec2 *v, const Vec2 *rot)
{
    f32 x1, x2, x3, x4;

    x1 = v->x;
    x2 = rot->x;
    x3 = v->y;
    x4 = rot->y;
    out->x = x1 * x2 - x3 * x4;
    out->y = sh4_fmac(x4, x1, x3 * x2);
    return out;
}
