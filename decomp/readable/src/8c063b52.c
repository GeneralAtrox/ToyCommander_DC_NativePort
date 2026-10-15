#include "game.h"

/* out = a - b, component-wise. */
Quat *Quat_Sub(Quat *out, const Quat *a, const Quat *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 w = a->w - b->w;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    return out;
}
