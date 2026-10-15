#include "game.h"

/* Draws a bevelled box for the half of the rectangle that the direction bits select: the edge opposite the
 * direction moves to the midpoint, then Lib_DrawBevelBox draws the reduced rectangle. */
void Lib_DrawBevelHalfBox(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    f32 mid_x;
    f32 mid_y;
    u32 dir;

    mid_x = x0 + (x1 - x0) * 0.5f;
    mid_y = y0 + (y1 - y0) * 0.5f;

    dir = style & LIB_BEVEL_DIR_MASK;
    if (dir == LIB_BEVEL_DIR_LEFT) {
        x1 = mid_x;
    } else if (dir == LIB_BEVEL_DIR_RIGHT) {
        x0 = mid_x;
    } else if (dir == LIB_BEVEL_DIR_UP) {
        y1 = mid_y;
    } else {
        y0 = mid_y;
    }

    sh4_set_r(14, sh4_r(14));
    Lib_DrawBevelBox(style, argb, x0, y0, x1, y1);
}
