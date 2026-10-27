#include "game.h"

/* out = a x b */
static Vec3 Lib_CrossVec3(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->y * b->z - a->z * b->y;
    out.y = a->z * b->x - a->x * b->z;
    out.z = a->x * b->y - a->y * b->x;
    return out;
}

static f32 Lib_AbsF32(f32 v)
{
    return (v < 0.0f) ? -v : v;
}

/* Tests a cylinder (axisA-axisB, radius) lying parallel to the quad's plane: 1 when one of the two lines where
 * its sides cross the plane passes a point inside the quad. */
u32 Lib_CylinderCrossesQuad(const f32 *c0, const f32 *c1, const f32 *c2, const f32 *c3, const f32 *normal, const f32 *axisA, const f32 *axisB, f32 radius)
{
    const Vec3 *p0 = (const Vec3 *)c0;
    const Vec3 *pA = (const Vec3 *)axisA;
    const Vec3 *pB = (const Vec3 *)axisB;
    const Vec3 *nrm = (const Vec3 *)normal;
    Vec3 axis;
    Vec3 side;
    Vec3 dir;
    Vec3 end1;  /* holds c0 - axisA first, then the first end point */
    Vec3 offset;
    Vec3 center;
    Vec3 end2;
    f32 axisDot;
    f32 planeDot;
    f32 startDot;
    f32 t;
    f32 halfSq;
    f32 lenSq;
    f32 scale;

    axis.x = pB->x - pA->x;
    axis.y = pB->y - pA->y;
    axis.z = pB->z - pA->z;
    Vec3_Normalize(&axis, &axis);

    /* Axis (nearly) along the quad's normal: not parallel to the plane. */
    axisDot = Vec3_Dot(&axis, nrm);
    if (Lib_AbsF32(axisDot) > 0.9999f) {
        return 0u;
    }

    /* side = axis x normal; dir = axis x side, the in-plane direction across the cylinder. */
    side = Lib_CrossVec3(&axis, nrm);
    dir = Lib_CrossVec3(&axis, &side);
    Vec3_Normalize(&dir, &dir);
    planeDot = Vec3_Dot(&dir, nrm);

    /* t: where the axis meets the plane, measured along dir from pA. */
    end1.x = p0->x - pA->x;
    end1.y = p0->y - pA->y;
    end1.z = p0->z - pA->z;
    startDot = Vec3_Dot(&end1, nrm);
    t = startDot / planeDot;

    /* Squared half-width of the cylinder's cut in the plane; tiny values count as zero. */
    halfSq = radius * radius - t * t;
    if (Lib_AbsF32(halfSq) < 0.0001f) {
        halfSq = 0.0f;
    }
    if (halfSq < 0.0f) {
        return 0u;
    }

    /* offset: the half-width along side, scaled so its length is the half-width. */
    lenSq = Vec3_LengthSq(&side);
    scale = sh4_fsqrt_rm(halfSq / lenSq);
    offset.x = side.x * scale;
    offset.y = side.y * scale;
    offset.z = side.z * scale;

    center.x = sh4_fmac(t, dir.x, pA->x);
    center.y = sh4_fmac(t, dir.y, pA->y);
    center.z = sh4_fmac(t, dir.z, pA->z);

    end1.x = center.x + offset.x;  /* overwrites c0 - axisA */
    end1.y = center.y + offset.y;
    end1.z = center.z + offset.z;
    end2.x = center.x - offset.x;
    end2.y = center.y - offset.y;
    end2.z = center.z - offset.z;

    if (Lib_QuadPointsContainPoint(&end1.x, c0, c1, c2, c3, normal)) {
        return 1u;
    }
    if (Lib_QuadPointsContainPoint(&end2.x, c0, c1, c2, c3, normal)) {
        return 1u;
    }
    return 0u;
}
