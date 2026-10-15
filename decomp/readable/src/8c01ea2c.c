#include "game.h"

/* Subtracts b from a component-wise, stores the result in a and returns a. */
Vec3 *ScriptVec3_SubFrom(Vec3 *a, const Vec3 *b)
{
    a->x = a->x - b->x;
    a->y = a->y - b->y;
    a->z = a->z - b->z;
    return a;
}
