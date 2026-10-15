#include "game.h"

/* Builds the rotation of angle about axis: a Z rotation composed with the frame made from axis. */
void Mat3_FromAxisAngle(Mat3 *out, const Vec3 *axis, s32 angle, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 pass_fr9, f32 unused_fr10, f32 pass_fr11)
{
    Mat3 frame;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)pass_fr9;
    (void)unused_fr10;
    (void)pass_fr11;

    Mat3_FromForward(&frame, axis, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_SetRotZ(out, angle);
    Mat3_Mul(out, out, &frame);
    Mat3_Transpose(&frame, &frame);
    Mat3_Mul(out, &frame, out);
}
