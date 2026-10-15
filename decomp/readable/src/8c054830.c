#include "game.h"

/* Draws the screen segment a-b as a double line: the segment is drawn again on each side of itself, shifted
 * by g_lineWidth perpendicular to it on the screen (the shift is axis-aligned when the segment is). */
void Draw_LineProjected(const ScreenPoint *a, const ScreenPoint *b, u32 color)
{
    u32 r14 = sh4_r(14);
    ScreenPoint a_minus = *a;
    ScreenPoint b_minus = *b;
    ScreenPoint a_plus = *a;
    ScreenPoint b_plus = *b;
    f32 dx;
    f32 dy;
    f32 line_width;
    f32 offset_x;
    f32 offset_y;
    f32 len_sq;
    f32 scale;

    dx = b->x - a->x;
    dy = a->y - b->y;
    line_width = g_lineWidth;

    if (dx == 0.0f && dy == 0.0f) {
        return;
    }

    if (dx == 0.0f) {
        offset_x = line_width;
        offset_y = 0.0f;
    } else if (dy == 0.0f) {
        offset_x = 0.0f;
        offset_y = line_width;
    } else {
        len_sq = dx * dx;
        len_sq = dy * dy + len_sq;
        scale = line_width * sh4_fsrra(len_sq);
        offset_x = dy * scale;
        offset_y = dx * scale;
    }

    a_minus.x = a->x - offset_x;
    a_minus.y = a->y - offset_y;
    b_minus.x = b->x - offset_x;
    b_minus.y = b->y - offset_y;
    a_plus.x = a->x + offset_x;
    a_plus.y = a->y + offset_y;
    b_plus.x = b->x + offset_x;
    b_plus.y = b->y + offset_y;

    sh4_set_r(14, r14);
    Draw_PutLineVertex(&a_minus, color);
    sh4_set_r(14, r14);
    Draw_PutLineVertex(&b_minus, color);
    sh4_set_r(14, r14);
    Draw_PutLineVertex(&a_plus, color);
    sh4_set_r(14, r14);
    Draw_PutLineVertex(&b_plus, color);

    /* Marker word left 0x20 below the caller's r14 (not written on the early return). */
    *(u32 *)(uintptr_t)(r14 - 0x20u) = 0xf0000000u;
}
