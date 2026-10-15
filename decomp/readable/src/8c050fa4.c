#include "game.h"

/* Multiplies each component of *v by s, in place. */
void Vec3_ScaleInPlace(Vec3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}
