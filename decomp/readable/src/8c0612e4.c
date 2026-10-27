#include "game.h"

/* Squared length of v: the inner product of v with itself, rounded once as the SH-4 fipr does. The fourth
 * component is zero, as the hardware inner product takes four lanes. */
f32 Vec3_LengthSq(const Vec3 *v)
{
    f32 components[4];

    components[0] = v->x;
    components[1] = v->y;
    components[2] = v->z;
    components[3] = 0.0f;
    return sh4_fipr(components, components);
}
