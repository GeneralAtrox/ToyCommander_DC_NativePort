#include "game.h"

/* Scales q to unit length into out. sh4_fsrra gives an approximate 1/sqrt, as on the SH-4 hardware. */
Quat *Quat_Normalize(Quat *out, const Quat *q)
{
    f32 xyz_sq = Vec3_LengthSq((const Vec3 *)q);
    f32 x = q->x;
    f32 y = q->y;
    f32 z = q->z;
    f32 w = q->w;
    f32 len_sq = w * w + xyz_sq;
    f32 inv_len = sh4_fsrra(len_sq);

    out->x = x * inv_len;
    out->y = y * inv_len;
    out->z = z * inv_len;
    out->w = inv_len * w;
    return out;
}
