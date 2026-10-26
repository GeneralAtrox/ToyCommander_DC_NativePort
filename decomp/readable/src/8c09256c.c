#include "game.h"

/* |x| by clearing the sign bit only. */
static f32 AbsF32(f32 x)
{
    union { f32 f; u32 u; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* out = a - b */
static void VecSub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = start + t * dir (fused multiply-add, as the FPU's fmac does it) */
static void VecAlong(Vec3 *out, const Vec3 *start, const Vec3 *dir, f32 t)
{
    out->x = sh4_fmac(t, dir->x, start->x);
    out->y = sh4_fmac(t, dir->y, start->y);
    out->z = sh4_fmac(t, dir->z, start->z);
}

/* Signed distance of p from the plane through planePoint, along normal. */
static f32 PlaneDepth(Vec3 *scratch, const Vec3 *p, const Vec3 *planePoint, const Vec3 *normal)
{
    VecSub(scratch, p, planePoint);
    return Vec3_Dot(scratch, normal);
}

/* Keeps the contact when its depth is below the best depth so far. */
static void OfferContact(Vec3 *point, f32 *minDepth, const Vec3 *contact, f32 depth)
{
    if (*minDepth > depth) {
        *minDepth = depth;
        *point = *contact;
    }
}

/* The contact on the edge at parameter t, kept only when it lies along the capsule's axis
 * (0 < along < capLenSq). */
static void OfferSideContact(Vec3 *point, f32 *minDepth, Vec3 *contact, Vec3 *scratch,
                             const Vec3 *edgeStart, const Vec3 *edgeDir, f32 t,
                             const Vec3 *capStart, const Vec3 *capDir, f32 capLenSq,
                             const Vec3 *planePoint, const Vec3 *normal)
{
    f32 along;
    VecAlong(contact, edgeStart, edgeDir, t);
    VecSub(scratch, contact, capStart);
    along = Vec3_Dot(scratch, capDir);
    if (along > 0.0f && capLenSq > along) {
        OfferContact(point, minDepth, contact, PlaneDepth(scratch, contact, planePoint, normal));
    }
}

/* Depth of box edge edgeA-edgeB (a side edge of the face through planePoint with normal) into the tapered
 * capsule capA-capB, measured along normal from the face plane. A depth below *minDepth replaces it and point. */
void Lib_EdgeTaperedCapsuleDepth(f32 *point, f32 *minDepth, const f32 *planePoint, const f32 *normal, const f32 *edgeA, const f32 *edgeB, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    const Vec3 *capStart = (const Vec3 *)capA;
    const Vec3 *capEnd = (const Vec3 *)capB;
    const Vec3 *edgeStart = (const Vec3 *)edgeA;
    const Vec3 *planeOrigin = (const Vec3 *)planePoint;
    const Vec3 *planeNormal = (const Vec3 *)normal;
    Vec3 *contactOut = (Vec3 *)point;
    Vec3 capDir;
    Vec3 edgeDir;
    Vec3 scratch;
    Vec3 contact;
    Vec3 contactB;
    f32 axisDot;
    f32 distSq;

    VecSub(&capDir, capEnd, capStart);
    VecSub(&edgeDir, (const Vec3 *)edgeB, edgeStart);
    axisDot = Vec3_Dot(&capDir, &edgeDir);

    /* The edge meets one of the capsule's end caps: that cap's contact is the answer. */
    if (axisDot < 0.0f) {
        f32 t;
        VecSub(&scratch, capStart, edgeStart);
        t = Vec3_Dot(&scratch, &capDir) / axisDot;
        if (!(t < 0.0f)) {
            VecAlong(&contact, edgeStart, &edgeDir, t);
            distSq = Vec3_DistanceSq(&contact, capStart);
            if (radiusA * radiusA > distSq) {
                OfferContact(contactOut, minDepth, &contact, PlaneDepth(&scratch, &contact, planeOrigin, planeNormal));
                return;
            }
        }
    } else if (axisDot > 0.0f) {
        f32 t;
        VecSub(&scratch, capEnd, edgeStart);
        t = Vec3_Dot(&scratch, &capDir) / axisDot;
        if (!(t < 0.0f)) {
            VecAlong(&contact, edgeStart, &edgeDir, t);
            distSq = Vec3_DistanceSq(&contact, capEnd);
            if (radiusB * radiusB > distSq) {
                OfferContact(contactOut, minDepth, &contact, PlaneDepth(&scratch, &contact, planeOrigin, planeNormal));
                return;
            }
        }
    }

    /* Otherwise the edge may cross the tapered side: solve the quadratic in the edge parameter. */
    {
        Mat3 frame;
        f32 capLenSq = Vec3_LengthSq(&capDir);
        f32 slope;
        f32 e0, e1, e2;
        f32 a0, a1, a2;
        f32 radiusAtA2;
        f32 qa, qb, cc, disc;
        f32 invA, sqrtDisc;
        f32 t1, t2;

        Mat3_FromForward(&frame, &capDir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        slope = (radiusB - radiusA) * sh4_fsrra(capLenSq);

        e0 = Vec3_Dot(&edgeDir, &frame.row[0]);
        e1 = Vec3_Dot(&edgeDir, &frame.row[1]);
        e2 = Vec3_Dot(&edgeDir, &frame.row[2]);

        VecSub(&scratch, edgeStart, capStart);
        a0 = Vec3_Dot(&scratch, &frame.row[0]);
        a1 = Vec3_Dot(&scratch, &frame.row[1]);
        a2 = Vec3_Dot(&scratch, &frame.row[2]);

        radiusAtA2 = sh4_fmac(a2, slope, radiusA);

        qa = e0 * e0 + e1 * e1 - (slope * e2) * (slope * e2);
        qb = sh4_fmac(a1, e1, e0 * a0 - (radiusAtA2 * slope) * e2);
        cc = (a0 * a0 + a1 * a1) - radiusAtA2 * radiusAtA2;

        disc = qb * qb - qa * cc;
        if (AbsF32(disc) < 0.0001f) {
            disc = 0.0f;
        }
        if (!(disc > 0.0f)) {
            return;
        }
        if (AbsF32(qa) < 0.0001f) {
            return;
        }

        invA = 1.0f / qa;
        sqrtDisc = sh4_fsqrt_rm(disc);

        t1 = (sqrtDisc - qb) * invA;
        if (t1 < 0.0f) {
            return;
        }
        OfferSideContact(contactOut, minDepth, &contact, &scratch, edgeStart, &edgeDir, t1,
                         capStart, &capDir, capLenSq, planeOrigin, planeNormal);

        t2 = (-qb - sqrtDisc) * invA;
        if (t2 < 0.0f) {
            return;
        }
        OfferSideContact(contactOut, minDepth, &contactB, &scratch, edgeStart, &edgeDir, t2,
                         capStart, &capDir, capLenSq, planeOrigin, planeNormal);
    }
}
