#include "game.h"

/* Draws one dial needle: a line from (x, y) to the point `length` away, turned by an angle that depends on value. */
void Hud_DrawDialNeedle(f32 x, f32 y, f32 value, f32 length)
{
    const s32 zero_angle = -10922;
    Vec2 dir = {0};
    Vec2 offset = {0};
    Vec2 tip = {0};
    f32 sweep;
    s32 angle;

    sweep = Math_LerpProgress(43690.664f, 0.0f, 1.0f, value);
    /* sh4_ftrc, not a C cast: a C cast is undefined for NaN and out-of-range values */
    angle = zero_angle - sh4_ftrc(sweep);
    Vec2_FromAngle(&dir, angle);
    Vec2_Set(&offset, 0.0f, length);
    Vec2_Rotate(&tip, &dir, &offset);
    Draw_Line2D(0xffffffffu, x, y, x + tip.x, y + tip.y);
}
