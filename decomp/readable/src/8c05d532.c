#include "game.h"

/* Writes the negation of v to out and returns out. All components are read before any is written,
 * so out may alias v. */
Vec3 *CollVec_Negate(Vec3 *out, const Vec3 *v)
{
    f32 x = -v->x;
    f32 y = -v->y;
    f32 z = -v->z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
