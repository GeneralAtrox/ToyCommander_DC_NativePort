#include "game.h"

/* dst = from - to. */
static void Vec3_Difference(Vec3 *dst, const Vec3 *from, const Vec3 *to)
{
    dst->x = from->x - to->x;
    dst->y = from->y - to->y;
    dst->z = from->z - to->z;
}

/* Follows the pivot (anchor) with the camera transform cam: while the viewport's bump is active, cam is turned
 * about frame's second row by an angle set by how far its position is from target; the position is then kept
 * at a smoothed distance from the anchor. */
void Camera_SmoothFollow(Transform *cam, Viewport *vp, const Vec3 *target, const Vec3 *anchor, const Mat3 *frame, u32 unused_s1, s32 roll_scale, f32 rate)
{
    Vec3 offset;
    Vec3 target_offset;
    Mat3 rot;
    f32 target_dist;
    f32 smoothed;
    f32 dot;
    f32 turn;
    s32 angle;
    f32 pivot_len;
    f32 pivot_dist;
    f32 k;

    (void)unused_s1;

    if (vp->bump_on != 0) {
        Vec3_Difference(&offset, &cam->pos, target);
        target_dist = sh4_fsqrt_rm(Vec3_LengthSq(&offset));
        smoothed = target_dist;
        if (vp->bump_dist > target_dist) {
            smoothed = sh4_fmac(0.099999994f, target_dist, vp->bump_dist * 0.9f);
            cam->pos.x = sh4_fmac(-smoothed, frame->row[1].x, target->x);
            cam->pos.y = sh4_fmac(-smoothed, frame->row[1].y, target->y);
            cam->pos.z = sh4_fmac(-smoothed, frame->row[1].z, target->z);
        }
        vp->bump_dist = smoothed;

        Vec3_Difference(&target_offset, &cam->pos, target);
        dot = Vec3_Dot(&target_offset, &frame->row[1]);
        turn = dot / rate;
        Mat3_Transpose(&rot, &cam->rot);
        angle = sh4_ftrc(-((f32)roll_scale * turn));
        Mat3_FromAxisAngle(&rot, &rot.row[0], angle, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, target_offset.y, 0.0f, 0.0f);
        Mat3_Mul(&cam->rot, &rot, &cam->rot);

        if (0.0001f > smoothed) {
            vp->bump_on = 0;
            vp->bump_dist = 0.0f;
        }
    } else {
        vp->bump_dist = vp->bump_dist * 0.9f;
        if (0.0001f > vp->bump_dist) {
            vp->bump_dist = 0.0f;
        }
    }

    Vec3_Difference(&offset, &cam->pos, anchor);
    pivot_len = sh4_fsqrt_rm(Vec3_LengthSq(&offset));
    pivot_dist = pivot_len;
    if (pivot_len > vp->follow_dist + 0.0001f) {
        pivot_dist = sh4_fmac(0.099999994f, pivot_len, vp->follow_dist * 0.9f);
        k = pivot_dist * sh4_fsrra(Vec3_LengthSq(&offset));
        cam->pos.x = sh4_fmac(k, offset.x, anchor->x);
        cam->pos.y = sh4_fmac(k, offset.y, anchor->y);
        cam->pos.z = sh4_fmac(k, offset.z, anchor->z);
    }
    vp->follow_dist = pivot_dist;
}
