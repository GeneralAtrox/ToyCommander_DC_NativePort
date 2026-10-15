#include "game.h"

/* Draws one line segment between two screen points. */
static void draw_line(u32 color, const Vec2 *from, const Vec2 *to)
{
    Draw_Line2D(color, from->x, from->y, to->x, to->y);
}

/* Draws the lock marker around pt: a diamond whose arms turn with the clock and whose size follows the time
 * since the lock started. */
void Hud_DrawLockMarker(Viewport *vp, const ScreenPoint *pt, u32 color)
{
    /* The screen x and y of pt, read as a Vec2. */
    const Vec2 *centre = (const Vec2 *)&pt->x;
    f32 elapsed;
    f32 radius;
    u32 spin;
    Vec2 scale;
    Vec2 arm = { 0.0f, 0.0f };
    Vec2 side = { 0.0f, 0.0f };
    Vec2 minus_side = { 0.0f, 0.0f };
    /* scale is no longer needed after the Vec2_Mul calls, so its storage holds the minus arm end. */
    Vec2 *minus_arm = &scale;

    /* The tick difference is unsigned; when it reads as negative, it wrapped, so add 2^32 back. */
    elapsed = (f32)(s32)(g_gameTime - VIEWPORT_LOCK_TIME(vp));
    if (elapsed < 0.0f) {
        elapsed = elapsed + 4294967296.0f;
    }
    radius = Math_LerpProgress(2.0f, 1.0f, 500.0f, elapsed) * 12.0f;
    scale.x = radius;
    scale.y = radius;

    /* One turn every 1024 ticks; 0x2000 is 45 degrees. */
    spin = (g_gameTime << 6) & 0xffffu;
    Vec2_FromAngle(&arm, (s32)(0x2000u + spin));
    side.x = -arm.y;
    side.y = arm.x;
    Vec2_Mul(&arm, &arm, &scale);
    Vec2_Mul(&side, &side, &scale);

    Vec2_Sub(minus_arm, centre, &arm);
    Vec2_AddTo(&arm, centre);
    Vec2_Sub(&minus_side, centre, &side);
    Vec2_AddTo(&side, centre);

    PvrHeader_SubmitFlatNoDepth();
    Draw_SetLineWidth(3.0f);
    draw_line(color, minus_arm, &side);
    draw_line(color, &side, &arm);
    draw_line(color, &arm, &minus_side);
    draw_line(color, minus_arm, &minus_side);
    Draw_SetLineWidth(1.0f);
}
