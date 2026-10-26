#include "game.h"

/* Dot product of two quaternions: the xyz part comes from Vec3_Dot, the w product is added on top. */
f32 Quat_Dot(const Quat *a, const Quat *b)
{
    f32 xyz_dot;

    xyz_dot = Vec3_Dot((const Vec3 *)a, (const Vec3 *)b);

    /* One fused multiply-add with a single rounding, as the SH-4 fmac does it. */
    return sh4_fmac(b->w, a->w, xyz_dot);
}
