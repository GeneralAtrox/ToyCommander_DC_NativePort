#include "game.h"

/* Ray against a cylinder with tapered ends: the near end cap, the curved side, and the far cap bounding the slab.
 * Returns the ray distance to the first hit and writes the hit point to *hit; returns g_floatMax when it misses. */
f32 Shape_RayHitCylinder(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, const CylinderBody *cylinder)
{
    Vec3 axis;
    Vec3 to_a;
    Vec3 to_b;
    Vec3 local_origin;
    Vec3 local_dir;
    Mat3 frame;
    const Vec3 *near_to;
    const Vec3 *far_to;
    const Vec3 *near_cap;
    const f32 *near_radius;
    f32 axis_dot_dir;
    f32 inv_dot;
    f32 t_near = 0.0f;
    f32 t_far = g_floatMax;
    f32 dist_sq;
    f32 cap_radius_sq;
    f32 inv_axis_len;
    f32 radius_slope;
    f32 radius_at_origin;
    f32 dir_z_scaled;
    f32 quad_a;
    f32 quad_half_b;
    f32 quad_c;
    f32 disc;
    f32 root;

    CollVec_Sub(&axis, &cylinder->end_b, &cylinder->end_a);
    CollVec_Sub(&to_a, &cylinder->end_a, origin);
    CollVec_Sub(&to_b, &cylinder->end_b, origin);

    /* Parameters where the ray crosses the planes of the two end caps. The ray is only tested against the caps
     * when it is not parallel to the axis. */
    axis_dot_dir = Vec3_Dot(&axis, dir);
    if (axis_dot_dir > 0.0001f || axis_dot_dir < -0.0001f) {
        inv_dot = 1.0f / axis_dot_dir;
        if (inv_dot > 0.0f) {
            near_to = &to_a;
            far_to = &to_b;
            near_cap = &cylinder->end_a;
            near_radius = &cylinder->radius_a;
        } else {
            near_to = &to_b;
            far_to = &to_a;
            near_cap = &cylinder->end_b;
            near_radius = &cylinder->radius_b;
        }
        t_near = Vec3_Dot(&axis, near_to) * inv_dot;
        t_far = Vec3_Dot(&axis, far_to) * inv_dot;

        if (t_near > 0.0f) {
            CollVec_Scale(hit, dir, t_near);
            CollVec_AddTo(hit, origin);
            dist_sq = Vec3_DistanceSq(hit, near_cap);
            cap_radius_sq = Coll_Square(*near_radius);
            if (cap_radius_sq > dist_sq) {
                return t_near;
            }
        } else {
            if (!(t_far > 0.0f)) {
                return g_floatMax;
            }
            t_near = 0.0f;
        }
    }

    /* Side of the cylinder: work in a frame whose z axis runs along the cylinder. The origin is taken relative
     * to end_a, and the radius grows linearly along the axis. */
    Mat3_FromForward(&frame, &axis, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Xmtrx_LoadMat3(&frame);
    Xmtrx_TransformDir(&local_dir, dir);
    Xmtrx_TransformDir(&local_origin, &to_a);
    CollVec_Negate(&local_origin, &local_origin);

    inv_axis_len = CollVec_InvLength(&axis);
    radius_slope = (cylinder->radius_b - cylinder->radius_a) * inv_axis_len;
    radius_at_origin = sh4_fmac(local_origin.z, radius_slope, cylinder->radius_a);
    dir_z_scaled = local_dir.z * radius_slope;

    /* Quadratic in the ray distance: quad_a t^2 - 2 quad_half_b t + quad_c = 0. */
    quad_a = sh4_fmac(dir_z_scaled, dir_z_scaled, sh4_fmac(local_dir.x, local_dir.x, local_dir.y * local_dir.y));
    quad_half_b = radius_at_origin * dir_z_scaled - local_origin.x * local_dir.x - local_origin.y * local_dir.y;
    quad_c = sh4_fmac(local_origin.x, local_origin.x, local_origin.y * local_origin.y) - radius_at_origin * radius_at_origin;
    disc = quad_half_b * quad_half_b - quad_a * quad_c;
    if (!(disc > 0.0f)) {
        return g_floatMax;
    }

    root = (quad_half_b - sh4_fsqrt_rm(disc)) / quad_a;
    if (root > t_near && t_far > root) {
        CollVec_Scale(hit, dir, root);
        CollVec_AddTo(hit, origin);
        return root;
    }
    return g_floatMax;
}
