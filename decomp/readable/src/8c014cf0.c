#include "game.h"

/* Rotates v by rot, where rot holds (cos, sin) of the angle. Both inputs are read before out is written, so out
 * may alias v or rot. */
Vec2 *Vec2_Rotate(Vec2 *out, const Vec2 *v, const Vec2 *rot)
{
    f32 cos_a = rot->x;
    f32 sin_a = rot->y;
    f32 x_cos = v->x * cos_a;
    f32 y_sin = v->y * sin_a;
    f32 y_cos = v->y * cos_a;
    f32 x = x_cos - y_sin;
    f32 sin_x = sin_a * v->x;
    f32 y = sin_x + y_cos;

    out->x = x;
    out->y = y;
    return out;
}
