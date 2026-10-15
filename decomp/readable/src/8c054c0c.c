#include "game.h"

/* Draws a line between two projected points, unless either one is behind the camera or was never projected. */
void Draw_LineProjectedIfVisible(const ScreenPoint *a, const ScreenPoint *b, u32 color)
{
    if (a->w.bits == SCREEN_POINT_BEHIND || a->w.bits == SCREEN_POINT_UNSET) {
        return;
    }
    if (b->w.bits == SCREEN_POINT_BEHIND || b->w.bits == SCREEN_POINT_UNSET) {
        return;
    }
    Draw_LineProjected(a, b, color);
}
