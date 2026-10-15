#include "game.h"

/* Cosine of a fixed-point angle, computed by the SH-4 fsca instruction (sin and cos come out together). */
f32 Math_Cos(s32 angle)
{
    f32 sin_out;
    f32 cos_out;

    sh4_fsca((u32)angle, &sin_out, &cos_out);
    return cos_out;
}
