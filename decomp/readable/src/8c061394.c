#include "game.h"

/* Dot product of *v with (x, y, z). The sum is accumulated in x, y, z order, then + 0.0f:
 * the SH-4 fipr also adds a zero fourth term, and that turns a -0 sum into +0. */
f32 Vec3_DotXyz(const Vec3 *v, f32 x, f32 y, f32 z)
{
    f32 dot;

    dot = x * v->x;
    dot = dot + y * v->y;
    dot = dot + z * v->z;
    return dot + 0.0f;
}
