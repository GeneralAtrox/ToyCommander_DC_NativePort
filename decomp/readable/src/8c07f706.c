#include "game.h"

/* Cross product out = a x b for 3-float vectors. Writes out[2] first, then out[1], then out[0]. */
f32 *Lib_Vec3CrossB(f32 *out, const f32 *a, const f32 *b)
{
    f32 bx;
    f32 ax;
    f32 by;
    f32 ay;
    f32 bz;
    f32 az;
    f32 ay_bx;
    f32 ay_bz;
    f32 az_bx;
    f32 az_by;
    f32 ax_by;
    f32 ax_bz;

    bx = b[0];
    ax = a[0];
    by = b[1];
    ay = a[1];
    bz = b[2];
    az = a[2];

    ay_bx = ay * bx;
    ay_bz = ay * bz;
    az_bx = az * bx;
    az_by = az * by;
    ax_by = ax * by;
    ax_bz = ax * bz;

    out[2] = ax_by - ay_bx;
    out[1] = az_bx - ax_bz;
    out[0] = ay_bz - az_by;
    return out;
}
