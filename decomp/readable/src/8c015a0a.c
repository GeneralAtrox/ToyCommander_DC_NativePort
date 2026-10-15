#include "game.h"

/* Draws the two needles of the HUD dial, one above the other, then resets the line width. */
void Hud_DrawDialNeedles(f32 x, f32 y, f32 value_a, f32 value_b)
{
    f32 needle_x;

    PvrHeader_Submit(&g_pvrHeaders[4]);

    g_lineWidth = 3.0f * 0.5f;

    needle_x = x + 31.0f;
    Hud_DrawDialNeedle(needle_x, y + 30.0f, value_a, 27.0f);
    Hud_DrawDialNeedle(needle_x, y + 95.0f, value_b, 27.0f);

    Draw_SetLineWidth(1.0f);
}
