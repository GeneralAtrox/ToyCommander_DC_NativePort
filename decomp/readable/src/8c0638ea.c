#include "game.h"

/* IEEE single-precision square root (fsqrt). Not declared in game.h. */
f32 sqrtf(f32 x);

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
    dot = dot + to->w * from->w;
    if (dot < -1.0f) {
        dot = -1.0f;
    } else if (dot > 1.0f) {
        dot = 1.0f;
    }

    sinTheta = sqrtf(1.0f - dot * dot);
    if (sinTheta < 1.0e-4f) {
        *out = *from;
        return out;
    }

    if (sinTheta < 1.0e-3f) {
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
    out->x = out->x + w2 * to->x;
    out->y = out->y + w2 * to->y;
    out->z = out->z + w2 * to->z;
    out->w = w2 * to->w + from->w * w1;

    return Quat_Normalize(out, out);
}
