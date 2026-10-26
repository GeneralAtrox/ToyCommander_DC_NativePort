#include "game.h"

/* Binary angle (0x10000 is a full turn) of atan2(y, x). 10430.378 = 65536 / (2 * pi). */
static s32 binary_atan2(f32 y, f32 x)
{
    f32 radians = Math_Atan2(y, x);

    return sh4_ftrc(radians * 10430.378f);
}

/* Pitch and yaw (binary angles) of the direction (x, y, z). */
static void direction_angles(f32 x, f32 y, f32 z, s32 *pitch, s32 *yaw)
{
    f32 horizontal = sh4_fsqrt_rm(sh4_fmac(x, x, z * z));

    *pitch = binary_atan2(-y, horizontal);
    *yaw = binary_atan2(-x, z);
}

/* Difference to, taken the short way round a full turn: in [-32768, 32768]. */
static s32 angle_difference(s32 from, s32 to)
{
    s32 diff = (s32)((u32)to - (u32)from);

    if (diff > 32768) {
        diff -= 65536;
    } else if (diff < -32768) {
        diff += 65536;
    }
    return diff;
}

/* Moves the angle from towards to by at most max_turn. */
static s32 turn_angle(s32 from, s32 to, s32 max_turn)
{
    s32 diff = angle_difference(from, to);

    if (Math_AbsInt(diff) > max_turn) {
        if (diff > 0) {
            return (s32)((u32)from + (u32)max_turn);
        }
        return (s32)((u32)from - (u32)max_turn);
    }
    return (s32)((u32)from + (u32)diff);
}

/* out = a x b */
static void vec3_cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 result;

    result.x = a->y * b->z - a->z * b->y;
    result.y = a->z * b->x - a->x * b->z;
    result.z = a->x * b->y - a->y * b->x;
    *out = result;
}

/* Turns the transform's rotation towards target by at most max_turn per axis, then sets vel to the new forward
 * direction at its old speed. The current angles are read from the z components of the rotation rows. */
void Transform_TurnToward(Transform *xf, Vec3 *vel, const Vec3 *target, s32 max_turn, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 unused_fr9, f32 unused_fr10, f32 unused_fr11)
{
    Vec3 *side = &xf->rot.row[0];
    Vec3 *up = &xf->rot.row[1];
    Vec3 *forward = &xf->rot.row[2];
    Vec3 delta;
    s32 target_pitch;
    s32 target_yaw;
    s32 current_pitch;
    s32 current_yaw;
    s32 pitch;
    s32 yaw;
    f32 sin_pitch;
    f32 cos_pitch;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 speed;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)unused_fr9;
    (void)unused_fr10;
    (void)unused_fr11;

    delta.x = target->x - xf->pos.x;
    delta.y = target->y - xf->pos.y;
    delta.z = target->z - xf->pos.z;

    direction_angles(delta.x, delta.y, delta.z, &target_pitch, &target_yaw);
    direction_angles(side->z, up->z, forward->z, &current_pitch, &current_yaw);

    pitch = turn_angle(current_pitch, target_pitch, max_turn);
    yaw = turn_angle(current_yaw, target_yaw, max_turn);

    sh4_fsca((u32)pitch, &sin_pitch, &cos_pitch);
    sh4_fsca((u32)yaw, &sin_yaw, &cos_yaw);

    forward->x = -(cos_pitch * sin_yaw);
    forward->y = -sin_pitch;
    forward->z = cos_pitch * cos_yaw;

    up->x = 0.0f;
    up->y = 1.0f;
    up->z = 0.0f;
    vec3_cross(side, up, forward);
    Vec3_Normalize(side, side);
    vec3_cross(up, forward, side);
    Vec3_Normalize(up, up);

    speed = sh4_fsqrt_rm(Vec3_LengthSq(vel));
    vel->x = forward->x * speed;
    vel->y = forward->y * speed;
    vel->z = forward->z * speed;

    Mat3_Transpose((Mat3 *)xf, (const Mat3 *)xf);
}
