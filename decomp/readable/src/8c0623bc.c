#include "game.h"

/* |x| for the comparison below. */
static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* out = a x b. Both inputs are read before out is written, so out may alias either one. */
static void cross_vec3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 c;

    c.x = (a->y * b->z) - (a->z * b->y);
    c.y = (a->z * b->x) - (a->x * b->z);
    c.z = (a->x * b->y) - (a->y * b->x);
    *out = c;
}

/* Builds an orthonormal rotation matrix. Row 2 is the normalized forward direction, row 0 is the side vector
 * (up x forward) and row 1 is recomputed from forward and side so that the three rows stay perpendicular. */
Mat3 *Mat3_FromForwardUp(Mat3 *out, const Vec3 *forward, const Vec3 *up)
{
    /* 0x8c062580: just under 0.99f, so the test is exact for the original's constant. */
    const f32 parallel_dot = 0.98999995f;
    Vec3 *right = &out->row[0];
    Vec3 *up_row = &out->row[1];
    Vec3 *fwd_row = &out->row[2];
    f32 dot;

    Vec3_NormalizeSafe(fwd_row, forward);
    Vec3_NormalizeSafe(up_row, up);
    dot = Vec3_Dot(fwd_row, up_row);

    if (dot > parallel_dot) {
        /* Forward and up agree, so up gives no side vector. Use world Y as the cross axis, or world Z when
         * forward is itself close to Y. */
        if (abs_f32(fwd_row->y) < parallel_dot) {
            right->x = fwd_row->z;
            right->y = 0.0f;
            right->z = -fwd_row->x;
        } else {
            right->x = -fwd_row->y;
            right->y = fwd_row->x;
            right->z = 0.0f;
        }
    } else {
        cross_vec3(right, up_row, fwd_row);
    }

    Vec3_Normalize(right, right);
    cross_vec3(up_row, fwd_row, right);

    return out;
}
