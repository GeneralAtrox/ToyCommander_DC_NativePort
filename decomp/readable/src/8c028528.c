#include "game.h"

/* Sets all three components of *v to value and returns v. */
Vec3 *Vec3_SetAll(Vec3 *v, f32 value)
{
    v->x = value;
    v->z = value;
    v->y = value;
    return v;
}
