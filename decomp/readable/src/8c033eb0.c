#include "game.h"

/* Sets all three components of *v to value and returns v. */
Vec3 *Vec3_Fill(Vec3 *v, f32 value)
{
    v->x = value;
    v->y = value;
    v->z = value;
    return v;
}
