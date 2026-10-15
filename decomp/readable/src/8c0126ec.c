#include "game.h"

/* Wraps an angle difference into (-32768, 32768] so the result is the shortest turn. */
static s32 wrap_delta(s32 delta)
{
    if (delta > ANGLE_HALF_TURN) {
        delta -= ANGLE_FULL_TURN;
    } else if (delta < -ANGLE_HALF_TURN) {
        delta += ANGLE_FULL_TURN;
    }
    return delta;
}

/* Writes the shortest pitch and yaw change from 'from' to 'to', as seen in the frame built from 'forward'.
 * Either output pointer may be NULL. */
void CamAngles_Delta(s32 *out_pitch, s32 *out_yaw, const Vec3 *to, const Vec3 *forward, const Vec3 *from, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 pass_fr9, f32 unused_fr10, f32 pass_fr11)
{
    Mat3 frame = { 0 };
    s32 to_pitch = 0;
    s32 to_yaw = 0;
    s32 from_pitch = 0;
    s32 from_yaw = 0;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)pass_fr9;
    (void)unused_fr10;
    (void)pass_fr11;

    Mat3_FromForward(&frame, forward, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CamAngles_FromDir(&from_pitch, &from_yaw, from, &frame);
    CamAngles_FromDir(&to_pitch, &to_yaw, to, &frame);

    if (out_pitch != NULL) {
        *out_pitch = wrap_delta((s32)((u32)to_pitch - (u32)from_pitch));
    }
    if (out_yaw != NULL) {
        *out_yaw = wrap_delta((s32)((u32)to_yaw - (u32)from_yaw));
    }
}
