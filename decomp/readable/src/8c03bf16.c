#include "game.h"

/* a += s * b, component-wise. Each component reads only its own input before writing it. */
Vec3 *K11Math_AddScaled(Vec3 *a, const Vec3 *b, f32 s)
{
    a->x = a->x + s * b->x;
    a->y = a->y + s * b->y;
    a->z = a->z + s * b->z;
    return a;
}
