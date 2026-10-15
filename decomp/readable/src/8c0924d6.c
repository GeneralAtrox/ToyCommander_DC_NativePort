#include "game.h"

/* Adds the 3-component vector v into acc in place and returns acc. */
f32 *Lib_Vec3AddToC(f32 *acc, const f32 *v)
{
    acc[0] = acc[0] + v[0];
    acc[1] = acc[1] + v[1];
    acc[2] = acc[2] + v[2];
    return acc;
}
