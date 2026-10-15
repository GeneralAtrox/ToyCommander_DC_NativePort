#include "game.h"

/* Component-wise sum of two quaternions, stored into out. Returns out. */
Quat *Quat_Add(Quat *out, const Quat *a, const Quat *b)
{
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = a->w + b->w;
    return out;
}
