#include "game.h"

/* Quaternion product out = a * b. The x, y, z part is a x b + b.w * a + a.w * b,
   and the w part is a.w * b.w minus the value returned by Vec3_Dot. */
Quat *Quat_Mul(Quat *out, const Quat *a, const Quat *b)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 aw = a->w;
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;
    f32 bw = b->w;
    f32 cross_x = ay * bz - az * by;
    f32 cross_y = az * bx - ax * bz;
    f32 cross_z = ax * by - ay * bx;
    f32 vec_dot;
    f32 w;

    vec_dot = Vec3_Dot((const Vec3 *)a, (const Vec3 *)b);
    w = aw * bw - vec_dot;

    out->x = cross_x + bw * ax + aw * bx;
    out->y = cross_y + bw * ay + aw * by;
    out->z = cross_z + bw * az + aw * bz;
    out->w = w;
    return out;
}
