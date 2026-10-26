#include "game.h"

static f32 Abs_f32(f32 value)
{
    return value < 0.0f ? -value : value;
}

/* Draws a 64 x 10 meter bar at (x, y): the filled part in green, the rest in red.
   The filled part is skipped when it is one unit or less wide. */
void Hud_DrawMeterBar(f32 x, f32 y, f32 fill)
{
    f32 width = 64.0f;
    f32 height = 10.0f;
    f32 depth = 0.9999999f;
    f32 fillEnd = sh4_fmac(width, fill, x);
    f32 barEnd = x + width;
    f32 bottom = y + height;
    f32 fillWidth;

    PvrHeader_SubmitAlphaNoDepth();

    fillWidth = fillEnd - x;
    if (Abs_f32(fillWidth) > 1.0f) {
        Draw_FlatRect(COLOR_METER_FILL, x, y, fillEnd, bottom, depth);
    } else {
        fillEnd = x;
    }

    Draw_FlatRect(COLOR_METER_EMPTY, fillEnd, y, barEnd, bottom, depth);
}
