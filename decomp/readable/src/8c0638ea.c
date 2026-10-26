#include "game.h"

/* Spherical interpolation from `from` to `to` by t, renormalized into out. Nearly identical rotations copy
 * `from`; nearly parallel ones fall back to a lerp. out may alias from or to, so the from part is written
 * first and the to part is read back from memory. */
Quat *Quat_Slerp(Quat *out, const Quat *from, const Quat *to, f32 t)
{
    f32 dot;
    f32 sinTheta;
    f32 theta;
    f32 invSin;
    f32 w1;
    f32 w2;

    dot = Vec3_Dot((const Vec3 *)from, (const Vec3 *)to);
    dot = sh4_fmac(to->w, from->w, dot);
    if (dot < -1.0f) {
        dot = -1.0f;
    } else if (dot > 1.0f) {
        dot = 1.0f;
    }

    sinTheta = sh4_fsqrt_rm(1.0f - dot * dot);
    if (sinTheta < 1.0e-6f) {
        *out = *from;
        return out;
    }

    if (sinTheta < 1.0e-4f) {
        w1 = 1.0f - t;
        w2 = t;
    } else {
        theta = Math_Atan2(sinTheta, dot);
        invSin = 1.0f / sinTheta;
        w1 = sinf((1.0f - t) * theta) * invSin;
        w2 = sinf(t * theta) * invSin;
    }

    out->x = from->x * w1;
    out->y = from->y * w1;
    out->z = from->z * w1;
    out->x = sh4_fmac(w2, to->x, out->x);
    out->y = sh4_fmac(w2, to->y, out->y);
    out->z = sh4_fmac(w2, to->z, out->z);
    out->w = sh4_fmac(from->w, w1, w2 * to->w);

    return Quat_Normalize(out, out);
}
