#include "game.h"

/* Writes the conjugate of q (vector part negated, w kept) to out and returns out. */
Quat *Quat_Conjugate(Quat *out, const Quat *q)
{
    out->x = -q->x;
    out->y = -q->y;
    out->z = -q->z;
    out->w = q->w;
    return out;
}
