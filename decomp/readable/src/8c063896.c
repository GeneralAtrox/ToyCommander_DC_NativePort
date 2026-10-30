#include "game.h"

/* Scales q to unit length into out. The length is taken over all four components (the vector part's squared
 * length from Vec3_LengthSq, plus w*w). The caller reads r5 afterwards, which the original leaves at &out->y. */
Quat *Quat_Normalize(Quat *out, const Quat *q)
{
    f32 lengthSq;
    f32 sumSq;
    f32 invLength;
    f32 x;
    f32 y;
    f32 z;

    lengthSq = Vec3_LengthSq((const Vec3 *)q);
    /* Kept in an f32 local so the sum is rounded before the reciprocal square root. */
    sumSq = sh4_fmac(q->w, q->w, lengthSq);
    invLength = sh4_fsrra(sumSq);

    /* out may overlap q, so the vector part is read before any store; w is read after the stores, as the
     * original does. */
    x = q->x;
    y = q->y;
    z = q->z;
    out->z = z * invLength;
    out->y = y * invLength;
    out->x = x * invLength;
    out->w = invLength * q->w;

    sh4_set_r(5, (u32)(uintptr_t)&out->y);
    return out;
}
