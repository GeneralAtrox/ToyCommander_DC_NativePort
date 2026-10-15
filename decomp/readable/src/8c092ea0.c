#include "game.h"

static f32 abs_f32(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* Clips segment a-b in place to the side dot(x, n) <= dot(planePoint, n). Returns 1 when the segment lies wholly on
 * the other side (then nothing is written). Otherwise the endpoint on the outside is moved to the crossing point. */
u32 Lib_ClipSegmentToPlane(f32 *a, f32 *b, const f32 *planePoint, const f32 *normal)
{
    const f32 parallelEpsilon = 0.0001f;
    Vec3 delta;
    Vec3 crossing;
    f32 planeDot;
    f32 aDot;
    f32 aMargin;
    f32 denom;
    f32 t;

    Lib_Vec3SubC(&delta.x, b, a);
    denom = Vec3_Dot(&delta, (const Vec3 *)normal);
    planeDot = Vec3_Dot((const Vec3 *)planePoint, (const Vec3 *)normal);
    aDot = Vec3_Dot((const Vec3 *)a, (const Vec3 *)normal);
    aMargin = planeDot - aDot;

    if (abs_f32(denom) < parallelEpsilon) {
        return (aMargin > 0.0f) ? 0u : 1u;
    }

    t = aMargin / denom;
    if (0.0f > t || t > 1.0f) {
        return (aMargin > 0.0f) ? 0u : 1u;
    }

    Lib_Vec3AddScaledC(&crossing.x, a, &delta.x, t);

    if (aMargin > 0.0f) {
        b[0] = crossing.x;
        b[1] = crossing.y;
        b[2] = crossing.z;
    } else {
        a[0] = crossing.x;
        a[1] = crossing.y;
        a[2] = crossing.z;
    }
    return 0u;
}
