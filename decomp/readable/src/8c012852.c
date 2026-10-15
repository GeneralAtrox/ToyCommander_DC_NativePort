#include "game.h"

/* dst = from - to. */
static void Vec3_Difference(Vec3 *dst, const Vec3 *from, const Vec3 *to)
{
    dst->x = from->x - to->x;
    dst->y = from->y - to->y;
    dst->z = from->z - to->z;
}

/* Follows the pivot with the transform xf: while active, xf is turned about frame's second row by an
 * angle set by how far its position is from target; the position is then kept at a smoothed distance
 * from pivot. The state block (param_r5) holds the smoothing values: 0x24c pivot distance, 0x250 active
 * flag, 0x254 smoothed target distance. */
void Camera_SmoothFollow(Transform *cam, Viewport *vp, const Vec3 *target, const Vec3 *anchor, const Mat3 *frame, u32 unused_s1, s32 roll_scale, f32 rate)
{
    s32 param_r4 = (s32)(uintptr_t)cam;
    s32 param_r5 = (s32)(uintptr_t)vp;
    (void)unused_s1;
    Transform *xf;
    u8 *state;
    u32 *active;
    f32 *smoothed_dist;
    f32 *pivot_dist;
    const Vec3 *pivot;
    Vec3 offset;
    Vec3 target_offset;
    Mat3 rot;
    f32 target_dist;
    f32 smoothed;
    f32 dot;
    f32 t;
    s32 angle;
    f32 pivot_len;
    f32 pivot_dist_new;
    f32 k;

    xf = cam;
    state = (u8 *)(uintptr_t)(u32)param_r5;
    active = (u32 *)(state + 0x250);
    smoothed_dist = (f32 *)(state + 0x254);
    pivot_dist = (f32 *)(state + 0x24c);
    pivot = anchor;

    if (*active != 0) {
        Vec3_Difference(&offset, &xf->pos, target);
        target_dist = sh4_fsqrt_rm(Vec3_LengthSq(&offset));
        smoothed = target_dist;
        if (*smoothed_dist > target_dist) {
            smoothed = 0.099999994f * target_dist + *smoothed_dist * 0.9f;
            xf->pos.x = -smoothed * frame->row[1].x + target->x;
            xf->pos.y = -smoothed * frame->row[1].y + target->y;
            xf->pos.z = -smoothed * frame->row[1].z + target->z;
        }
        *smoothed_dist = smoothed;

        Vec3_Difference(&target_offset, &xf->pos, target);
        dot = Vec3_Dot(&target_offset, &frame->row[1]);
        t = dot / rate;
        Mat3_Transpose((Mat3 *)&rot, (const Mat3 *)(uintptr_t)((u32)param_r4));
        angle = sh4_ftrc(-((f32)roll_scale * t));
        Mat3_FromAxisAngle(&rot, &rot.row[0], angle, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, target_offset.y, 0.0f, 0.0f);
        Mat3_Mul(&xf->rot, &rot, &xf->rot);

        if (0.0001f > smoothed) {
            *active = 0;
            *smoothed_dist = 0.0f;
        }
    } else {
        *smoothed_dist = *smoothed_dist * 0.9f;
        if (0.0001f > *smoothed_dist) {
            *smoothed_dist = 0.0f;
        }
    }

    Vec3_Difference(&offset, &xf->pos, pivot);
    pivot_len = sh4_fsqrt_rm(Vec3_LengthSq(&offset));
    pivot_dist_new = pivot_len;
    if (pivot_len > *pivot_dist + 0.0001f) {
        pivot_dist_new = 0.099999994f * pivot_len + *pivot_dist * 0.9f;
        k = pivot_dist_new * sh4_fsrra(Vec3_LengthSq(&offset));
        xf->pos.x = k * offset.x + pivot->x;
        xf->pos.y = k * offset.y + pivot->y;
        xf->pos.z = k * offset.z + pivot->z;
    }
    *pivot_dist = pivot_dist_new;
}
