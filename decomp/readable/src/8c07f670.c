#include "game.h"

/* Writes the negation of the three floats at v into out (out may alias v). */
f32 *Lib_Vec3NegateB(f32 *out, const f32 *v)
{
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];

    out[0] = -x;
    out[1] = -y;
    out[2] = -z;
    return out;
}
