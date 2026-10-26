#include "game.h"

/* Quaternion product out = a * b. The x, y, z part is a x b + b.w * a + a.w * b,
   and the w part is a.w * b.w minus the value returned by Vec3_Dot. */
Quat *Quat_Mul(Quat *out, const Quat *a, const Quat *b)
{
    u32 saved_r11 = sh4_r(11);
    u32 saved_r12 = sh4_r(12);
    u32 saved_r13 = sh4_r(13);
    f32 saved_fr12 = sh4_fr(12);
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
    f32 aw_bw = aw * bw;
    f32 vec_dot;
    f32 w;

    sh4_set_r(11, (u32)(uintptr_t)out);
    sh4_set_r(12, (u32)(uintptr_t)a);
    sh4_set_r(13, (u32)(uintptr_t)b);
    sh4_set_fr(12, aw_bw);
    vec_dot = Vec3_Dot((const Vec3 *)a, (const Vec3 *)b);
    out = (Quat *)(uintptr_t)sh4_r(11);
    w = sh4_fr(12) - vec_dot;

    out->x = sh4_fmac(aw, bx, sh4_fmac(bw, ax, cross_x));
    out->y = sh4_fmac(aw, by, sh4_fmac(bw, ay, cross_y));
    out->z = sh4_fmac(aw, bz, sh4_fmac(bw, az, cross_z));
    out->w = w;

    sh4_set_r(11, saved_r11);
    sh4_set_r(12, saved_r12);
    sh4_set_r(13, saved_r13);
    sh4_set_fr(12, saved_fr12);
    return out;
}
