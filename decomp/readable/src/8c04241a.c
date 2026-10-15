#include "game.h"

/* Signed yaw from the forward axis of m to dir, both flattened onto the XZ plane, in angle units (65536 per turn).
 * Returns 0 when either vector is too short to have a direction. */
s32 Mat3_YawTo(const Mat3 *m, const Vec3 *dir)
{
    /* Column 2 of m (the forward axis), flattened onto XZ. */
    Vec3 forward = { m->row[0].z, 0.0f, m->row[2].z };
    Vec3 flat_dir = { dir->x, 0.0f, dir->z };
    const f32 min_len_sq = 0.0001f;
    const f32 units_per_radian = 10430.378f; /* 65536 / (2 * pi) */
    f32 forward_len_sq;
    f32 flat_len_sq;
    f32 dot;
    f32 len_product;
    f32 inv_len_product;
    f32 scaled_dot;
    f32 angle_rad;
    f32 angle_units;
    f32 cross_a;
    f32 cross_b;
    s32 angle;

    forward_len_sq = Vec3_LengthSq(&forward);
    flat_len_sq = Vec3_LengthSq(&flat_dir);

    /* Written as !(x > min) so that a NaN length also returns 0. */
    if (!(forward_len_sq > min_len_sq)) {
        return 0;
    }
    if (!(flat_len_sq > min_len_sq)) {
        return 0;
    }

    dot = Vec3_Dot(&forward, &flat_dir);
    len_product = forward_len_sq * flat_len_sq;
    /* sh4_fsrra is 1 / sqrt, and the division below is by that reciprocal, so the value is dot * |forward| * |flat_dir|. */
    inv_len_product = sh4_fsrra(len_product);
    scaled_dot = dot / inv_len_product;

    angle_rad = Math_Acos(scaled_dot);
    angle_units = angle_rad * units_per_radian;
    angle = sh4_ftrc(angle_units);

    /* Negated when the XZ cross product forward x flat_dir is positive. */
    cross_a = forward.x * flat_dir.z;
    cross_b = forward.z * flat_dir.x;
    if (cross_a > cross_b) {
        return -angle;
    }
    return angle;
}
