#include "game.h"

/* Scales all four components of q by s and stores the result in out. */
Quat *Quat_Scale(Quat *out, const Quat *q, f32 s)
{
    f32 x = q->x * s;
    f32 y = q->y * s;
    f32 z = q->z * s;
    f32 w = q->w * s;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    return out;
}
