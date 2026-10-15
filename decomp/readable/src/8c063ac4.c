#include "game.h"

/* Copies a 4-float vector from src to dst with the xyz components negated
 * and w negated too; returns dst. */
Quat *Quat_Negate(Quat *out, const Quat *q)
{
    u32 param_1 = (u32)(uintptr_t)out;
    u32 param_2 = (u32)(uintptr_t)q;
    f32 *src = (f32 *)(uintptr_t)param_2;
    f32 *dst = (f32 *)(uintptr_t)param_1;
    f32 x = -src[0];
    f32 y = -src[1];
    f32 z = -src[2];

    dst[2] = z;
    dst[1] = y;
    dst[0] = x;
    dst[3] = -src[3];
    return (Quat *)(uintptr_t)param_1;
}
