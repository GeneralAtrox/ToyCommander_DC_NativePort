#include "game.h"

/* Spherical interpolation from a to b by t: out = a * wa + b * wb, with the weights taken from the angle between
 * a and b. When the angle has no sine (a and b nearly equal), out is a copy of a. */
Quat *Quat_SlerpDirect(Quat *out, const Quat *a, const Quat *b, f32 t)
{
    Quat fromScaled;
    Quat toScaled;
    f32 cosine;
    f32 angle;
    f32 sinAngle;
    f32 invSin;
    f32 oneMinusT;
    f32 fromWeight;
    f32 toWeight;

    cosine = Quat_Dot(a, b);
    if (cosine < -1.0f) {
        cosine = -1.0f;
    } else if (cosine > 1.0f) {
        cosine = 1.0f;
    }

    angle = Math_Acos(cosine);
    sinAngle = sinf(angle);
    if (sinAngle < 1e-6f) {
        *out = *a;
        return out;
    }

    invSin = 1.0f / sinAngle;
    oneMinusT = 1.0f - t;
    fromWeight = sinf(oneMinusT * angle) * invSin;
    toWeight = sinf(t * angle) * invSin;

    Quat_Scale(&fromScaled, a, fromWeight);
    Quat_Scale(&toScaled, b, toWeight);
    Quat_Add(out, &fromScaled, &toScaled);
    return out;
}
