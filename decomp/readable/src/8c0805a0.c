#include "game.h"

static f32 fabs_f(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* 1 when segment p0-p1 touches the tapered capsule from capA (radiusA) to capB (radiusB): an end inside it, an end
 * sphere, or the tapered side (a quadratic in the segment parameter). */
u32 Lib_SegmentHitsTaperedCapsule(const f32 *p0, const f32 *p1, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    const f32 epsilon = 1.0e-3f;
    Vec3 axis;
    Vec3 axis_dir;
    Mat3 frame;
    Vec3 a_to_p0;
    Vec3 seg;
    Vec3 p0_to_b;
    Vec3 hit;
    Vec3 seg_local;
    Vec3 start_local;
    f32 axis_len_sq;
    f32 inv_axis_len;
    f32 axis_len;
    f32 dir_dot;
    f32 inv_dir_dot;
    f32 start_dot;
    f32 t_a;
    f32 t_b;
    f32 slope;
    f32 start_radius;
    f32 seg_rate;
    f32 qa;
    f32 qb;
    f32 qc;
    f32 disc;
    f32 sqrt_disc;
    f32 inv_qa;
    f32 t;
    f32 axial;

    if (Lib_TaperedCylinderContainsPoint(p0, capA, capB, radiusA, radiusB)) {
        return 1u;
    }
    if (Lib_TaperedCylinderContainsPoint(p1, capA, capB, radiusA, radiusB)) {
        return 1u;
    }

    /* Capsule axis, its unit direction and the frame that maps world directions onto it. */
    Lib_Vec3SubB(&axis.x, capB, capA);
    axis_len_sq = Vec3_LengthSq(&axis);
    inv_axis_len = sh4_fsrra(axis_len_sq);
    Lib_Vec3ScaleB(&axis_dir.x, &axis.x, inv_axis_len);
    axis_len = axis_len_sq * inv_axis_len;
    Mat3_FromForward(&frame, &axis_dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    Lib_Vec3SubB(&a_to_p0.x, p0, capA);
    Lib_Vec3SubB(&seg.x, p1, p0);
    dir_dot = Vec3_Dot(&seg, &axis_dir);

    if (fabs_f(dir_dot) > epsilon) {
        inv_dir_dot = 1.0f / dir_dot;

        /* Where the segment crosses the plane through capA: inside the capsule's end sphere at capA? */
        start_dot = Vec3_Dot(&a_to_p0, &axis_dir);
        t_a = -(start_dot * inv_dir_dot);
        if (!(t_a < 0.0f) && !(t_a > 1.0f)) {
            Lib_Vec3AddScaledB(&hit.x, &a_to_p0.x, &seg.x, t_a);
            if (radiusA * radiusA > Vec3_LengthSq(&hit)) {
                return 1u;
            }
        }

        /* The same for the plane through capB. */
        Lib_Vec3SubB(&p0_to_b.x, capB, p0);
        t_b = Vec3_Dot(&p0_to_b, &axis_dir) * inv_dir_dot;
        if (!(t_b < 0.0f) && !(t_b > 1.0f)) {
            Lib_Vec3AddScaledB(&hit.x, p0, &seg.x, t_b);
            if (radiusB * radiusB > Vec3_DistanceSq(&hit, (const Vec3 *)capB)) {
                return 1u;
            }
        }
    }

    /* Segment and p0 - capA in the capsule's frame: the axis is z, the radius grows linearly along it. */
    Xmtrx_LoadMat3(&frame);
    Xmtrx_TransformDir(&start_local, &a_to_p0);
    Xmtrx_TransformDir(&seg_local, &seg);

    slope = (radiusB - radiusA) * inv_axis_len;
    start_radius = slope * start_local.z + radiusA;
    seg_rate = seg_local.z * slope;

    /* Quadratic qa t^2 - 2 qb t + qc = 0 for the side of the tapered cylinder (x/y distance = radius). */
    qa = seg_local.x * seg_local.x + seg_local.y * seg_local.y - seg_rate * seg_rate;
    qb = seg_local.x * start_local.x + start_local.y * seg_local.y - start_radius * seg_rate;
    qc = start_local.x * start_local.x + start_local.y * start_local.y - start_radius * start_radius;
    disc = qb * qb - qa * qc;
    if (!(disc > 0.0f)) {
        return 0u;
    }
    inv_qa = 1.0f / qa;
    sqrt_disc = sh4_fsqrt_rm(disc);

    t = (sqrt_disc - qb) * inv_qa;
    if (!(t < 0.0f) && !(t > 1.0f)) {
        axial = t * dir_dot + Vec3_Dot(&a_to_p0, &axis_dir);
        if (axial > 0.0f) {
            if (axis_len > axial) {
                return 1u;
            }
        }
    }

    /* The other root. */
    t = (-qb - sqrt_disc) * inv_qa;
    if (t < 0.0f) {
        return 0u;
    }
    if (t > 1.0f) {
        return 0u;
    }
    axial = t * dir_dot + Vec3_Dot(&a_to_p0, &axis_dir);
    if (!(axial > 0.0f)) {
        return 0u;
    }
    if (axis_len > axial) {
        return 1u;
    }
    return 0u;
}
