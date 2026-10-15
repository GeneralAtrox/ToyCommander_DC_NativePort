#include "game.h"

/* Adds a text element that has no string: the text id is OVERLAY_NO_TEXT. */
void Overlay_AddEmptyText(s32 x, s32 y, u32 value_20, u32 value_28, s32 style, f32 param_a, f32 param_b)
{
    Overlay_AddText(OVERLAY_NO_TEXT, x, y, value_20, value_28, style, param_a, param_b);
}
