#include "game.h"

/* Squared length of a vector; delegates to Vec3_LengthSq. */
f32 Vec3_MagnitudeSq(const Vec3 *v)
{
    return Vec3_LengthSq(v);
}
