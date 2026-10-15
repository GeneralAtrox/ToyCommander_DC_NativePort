#include "game.h"

/* Writes the unit direction (cos, sin) of an angle into out. The angle is a 16-bit fixed-point turn
 * (0x10000 = one full turn), which is what the SH-4 fsca instruction takes. */
Vec2 *Vec2_FromAngle(Vec2 *out, s32 angle)
{
    f32 sin_value;
    f32 cos_value;

    sh4_fsca((u32)angle, &sin_value, &cos_value);
    out->y = sin_value;
    out->x = cos_value;
    return out;
}
