#include "game.h"

/* FPSCR.DN=1: a denormal operand or result counts as a signed zero. */
static f32 s_dn(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return x * 0.0f;
    }
    return x;
}

static f32 s_fadd(f32 a, f32 b)
{
    return s_dn(s_dn(a) + s_dn(b));
}

static f32 s_fsub(f32 a, f32 b)
{
    return s_dn(s_dn(a) - s_dn(b));
}

static f32 s_fmul(f32 a, f32 b)
{
    return s_dn(s_dn(a) * s_dn(b));
}

/* Absolute value that keeps -0 as +0 and other values' bits. */
static f32 s_fabs(f32 x)
{
    if (x == 0.0f) {
        return 0.0f;
    }
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* a - b */
static Vec3 s_sub(const f32 *a, const f32 *b)
{
    Vec3 d;

    d.x = s_fsub(a[0], b[0]);
    d.y = s_fsub(a[1], b[1]);
    d.z = s_fsub(a[2], b[2]);
    return d;
}

/* base + dir * dist (a negative dist steps against dir). */
static Vec3 s_offset(const f32 *base, const Vec3 *dir, f32 dist)
{
    Vec3 p;

    p.x = s_fadd(base[0], s_fmul(dir->x, dist));
    p.y = s_fadd(base[1], s_fmul(dir->y, dist));
    p.z = s_fadd(base[2], s_fmul(dir->z, dist));
    return p;
}

/* a x b */
static Vec3 s_cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 c;

    c.x = s_fsub(s_fmul(a->y, b->z), s_fmul(a->z, b->y));
    c.y = s_fsub(s_fmul(a->z, b->x), s_fmul(a->x, b->z));
    c.z = s_fsub(s_fmul(a->x, b->y), s_fmul(a->y, b->x));
    return c;
}

static void s_set_vec(f32 *dst, const Vec3 *v)
{
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
}

/* Copies a point. The first two components are read before any store, the third after them: the
 * destination may overlap the source. */
static void s_copy_vec(f32 *dst, const f32 *src)
{
    f32 x = src[0];
    f32 y = src[1];

    dst[0] = x;
    dst[1] = y;
    dst[2] = src[2];
}

/* Takes closest as the contact point when it is nearer the centre than the candidate in out
 * (out->depth then holds that candidate's squared distance). */
static void s_keep_nearer(LibContact *out, const Vec3 *closest, const f32 *center, Vec3 *toClosest)
{
    f32 distSq;

    *toClosest = s_sub(&closest->x, center);
    distSq = Vec3_LengthSq(toClosest);
    if (s_dn(out->depth) > s_dn(distSq)) {
        s_copy_vec(out->point, &closest->x);
        s_set_vec(out->normal, toClosest);
        out->depth = distSq;
    }
}

/* The centre lies on the capsule's axis: the contact is taken against the end whose
 * projection on the axis is deeper. */
static void s_contact_on_axis(LibContact *out, const f32 *center, const f32 *capA, const f32 *capB, f32 sphereRadius, const Vec3 *unitAxis)
{
    Vec3 centerFromA;
    Vec3 centerFromB;
    f32 projA;
    f32 projB;

    centerFromA = s_sub(center, capA);
    centerFromB = s_sub(center, capB);
    projA = Vec3_Dot(unitAxis, &centerFromA);
    projB = Vec3_Dot(unitAxis, &centerFromB);
    if (s_fabs(s_dn(projA)) > s_fabs(s_dn(projB))) {
        out->normal[0] = -unitAxis->x;
        out->normal[1] = -unitAxis->y;
        out->normal[2] = -unitAxis->z;
        s_copy_vec(out->point, capB);
        out->depth = s_fsub(projB, sphereRadius);
    } else {
        s_set_vec(out->normal, unitAxis);
        s_copy_vec(out->point, capA);
        out->depth = s_fsub(-sphereRadius, projA);
    }
}

void Lib_SphereTaperedCapsuleContact(LibContact *out, const f32 *center, const f32 *capA, const f32 *capB, f32 sphereRadius, f32 radiusA, f32 radiusB)
{
    Vec3 axis;
    Vec3 centerFromA;
    Vec3 cross;
    Vec3 side;
    Vec3 topA;
    Vec3 lowA;
    Vec3 topB;
    Vec3 lowB;
    Vec3 closest;
    Vec3 toClosest = {0};
    Vec3 sum;
    f32 inverseLength;

    axis = s_sub(capB, capA);
    centerFromA = s_sub(center, capA);
    cross = s_cross(&centerFromA, &axis);
    /* The closest-point slot is the axis slot (raw.c's stack word 0x80); it holds axis until the first call. */
    closest = axis;

    if (0.0001f > Vec3_LengthSq(&cross)) {
        Vec3_Normalize(&cross, &axis);
        s_contact_on_axis(out, center, capA, capB, sphereRadius, &cross);
        return;
    }

    /* Unit direction across the capsule, perpendicular to the axis and to the centre. The end
     * discs of both ends are the diameters capX +- side * radiusX. */
    side = s_cross(&cross, &axis);
    Vec3_Normalize(&side, &side);
    topA = s_offset(capA, &side, radiusA);
    lowA = s_offset(capA, &side, -radiusA);
    topB = s_offset(capB, &side, radiusB);
    lowB = s_offset(capB, &side, -radiusB);

    /* Candidate 1 goes straight into out. */
    Lib_ClosestPointOnSegment(out->point, center, &topA.x, &lowA.x);
    toClosest = s_sub(out->point, center);
    s_set_vec(out->normal, &toClosest);
    out->depth = Vec3_LengthSq((const Vec3 *)out->normal);

    Lib_ClosestPointOnSegment(&closest.x, center, &lowA.x, &lowB.x);
    s_keep_nearer(out, &closest, center, &toClosest);

    Lib_ClosestPointOnSegment(&closest.x, center, &lowB.x, &topB.x);
    s_keep_nearer(out, &closest, center, &toClosest);

    Lib_ClosestPointOnSegment(&closest.x, center, &topB.x, &topA.x);
    s_keep_nearer(out, &closest, center, &toClosest);

    if (s_dn(out->depth) > 0.0001f) {
        inverseLength = sh4_fsrra(s_dn(out->depth));
        out->depth = s_fmul(out->depth, inverseLength);
        out->normal[0] = s_fmul(out->normal[0], inverseLength);
        out->normal[1] = s_fmul(out->normal[1], inverseLength);
        out->normal[2] = s_fmul(out->normal[2], inverseLength);
    } else {
        /* The centre is on the closest point: the normal points from the capsule middle to it. */
        out->depth = 0.0f;
        sum.x = s_fadd(capA[0], capB[0]);
        sum.y = s_fadd(capA[1], capB[1]);
        sum.z = s_fadd(capA[2], capB[2]);
        out->normal[0] = s_fadd(closest.x, s_fmul(-0.5f, sum.x));
        out->normal[1] = s_fadd(closest.y, s_fmul(-0.5f, sum.y));
        out->normal[2] = s_fadd(closest.z, s_fmul(-0.5f, sum.z));
        Vec3_Normalize((Vec3 *)out->normal, (const Vec3 *)out->normal);
    }

    if (Lib_QuadPointsContainPoint(center, &topA.x, &topB.x, &lowB.x, &lowA.x, &cross.x)) {
        out->depth = s_fsub(-sphereRadius, out->depth);
        out->normal[0] = -out->normal[0];
        out->normal[1] = -out->normal[1];
        out->normal[2] = -out->normal[2];
    } else {
        out->depth = s_fsub(out->depth, sphereRadius);
    }
}
