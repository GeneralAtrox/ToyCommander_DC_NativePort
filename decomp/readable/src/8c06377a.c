#include "game.h"

/* Dot product of two quaternions: the xyz part comes from Vec3_Dot, the w product is added on top. */
f32 Quat_Dot(const Quat *a, const Quat *b)
{
    f32 xyz_dot;
    f32 w_product;

    xyz_dot = Vec3_Dot((const Vec3 *)a, (const Vec3 *)b);

    /* Kept in a local: adding the product inline gives -0 on x86 where SH-4 gives +0. */
    w_product = a->w * b->w;

    return xyz_dot + w_product;
}
