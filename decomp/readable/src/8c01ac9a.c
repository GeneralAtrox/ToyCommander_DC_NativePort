#include "game.h"

/* Curves a stick deflection inside the unit circle: the length becomes (len + 3 len^3) / 4 and the direction
 * is kept. Deflections of length 1 or more are left alone. */
void Input_CurveStick(f32 *x, f32 *y)
{
    f32 stick_x = *x;
    f32 stick_y = *y;
    f32 len;
    f32 angle;
    s32 angle_fixed;
    f32 sin_v;
    f32 cos_v;
    f32 cube;
    f32 curved;

    len = sh4_fsqrt_rm(sh4_fmac(stick_y, stick_y, stick_x * stick_x));
    if (!(len < 1.0f)) {
        return;
    }

    angle = Math_Atan2(stick_y, stick_x);

    /* The angle as fsca reads it: 65536 steps per turn (10430.378 = 65536 / 2 pi). */
    angle_fixed = sh4_ftrc(angle * 10430.378f);
    sh4_fsca((u32)angle_fixed, &sin_v, &cos_v);

    cube = len * len * len;
    curved = sh4_fmac(3.0f, cube, len) * 0.25f;

    *x = curved * cos_v;
    *y = curved * sin_v;
}
