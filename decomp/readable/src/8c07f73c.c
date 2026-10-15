#include "game.h"

/* Reads the three floats at p as a vector. */
static Vec3 vec3_load(const f32 *p)
{
    Vec3 v;

    v.x = p[0];
    v.y = p[1];
    v.z = p[2];
    return v;
}

static Vec3 vec3_sub(Vec3 a, Vec3 b)
{
    Vec3 r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static Vec3 vec3_scale(Vec3 v, f32 s)
{
    Vec3 r;

    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

static Vec3 vec3_cross(Vec3 a, Vec3 b)
{
    Vec3 r;

    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

/* Signed gap along normal between the capsule's lowest end point and the plane through planePoint. Returns 1 and
 * sets out->depth to g_floatMax when the gap is at least LIB_SEPARATION_MIN_GAP; otherwise keeps the larger
 * gap in out (depth, normal scaled by normalScale, point) and returns 0. */
u32 Lib_TaperedCapsuleSeparation(LibContact *out, const f32 *planePoint, const f32 *normal, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB, f32 normalScale)
{
    Vec3 n = vec3_load(normal);
    Vec3 a = vec3_load(capA);
    Vec3 b = vec3_load(capB);
    Vec3 axis = vec3_sub(b, a);
    Vec3 perp = vec3_cross(axis, n);
    Vec3 lowA;
    Vec3 lowB;
    Vec3 low;
    f32 dotA;
    f32 dotB;
    f32 dotLow;
    f32 gap;

    /* The end points pushed by their radii perpendicular to the axis, against the normal. When the axis is
     * (nearly) parallel to the normal there is no such direction and the end points stay put. */
    if (Vec3_LengthSq(&perp) < 0.0001f) {
        lowA = a;
        lowB = b;
    } else {
        f32 invLen;

        perp = vec3_cross(axis, perp);
        invLen = sh4_fsrra(Vec3_LengthSq(&perp));

        lowA = vec3_sub(a, vec3_scale(perp, radiusA * invLen));
        lowB = vec3_sub(b, vec3_scale(perp, radiusB * invLen));
    }

    dotA = Vec3_Dot(&lowA, (const Vec3 *)normal);
    dotB = Vec3_Dot(&lowB, (const Vec3 *)normal);
    if (dotA > dotB) {
        low = lowA;
        dotLow = dotA;
    } else {
        low = lowB;
        dotLow = dotB;
    }

    /* planePoint is only handed to Vec3_Dot, never read here. */
    gap = Vec3_Dot((const Vec3 *)planePoint, (const Vec3 *)normal) - dotLow;
    if (gap >= LIB_SEPARATION_MIN_GAP) {
        out->depth = g_floatMax;
        return 1u;
    }
    /* A positive gap under the minimum counts as touching. */
    if (gap > 0.0f) {
        gap = 0.0f;
    }

    if (gap > out->depth) {
        out->depth = gap;
        out->normal[0] = n.x * normalScale;
        out->normal[1] = n.y * normalScale;
        out->normal[2] = n.z * normalScale;
        out->point[0] = low.x;
        out->point[1] = low.y;
        out->point[2] = low.z;
        return 0u;
    }
    return 0u;
}
