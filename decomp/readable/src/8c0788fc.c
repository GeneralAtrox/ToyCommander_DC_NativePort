#include "game.h"

/* |x| by clearing the sign bit (fabs only touches bits, so a NaN keeps its payload). */
static f32 bar_abs(f32 x)
{
    union { u32 u; f32 f; } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Pixels per step of the fill: the extent (width, or height for a vertical bar) over the divisor, and at
 * least 4 pixels. A zero divisor gives no step. */
static f32 bar_step_size(u32 style, f32 width, f32 height, f32 divisor)
{
    f32 extent = ((style & LIB_SCROLLBAR_VERTICAL_MASK) == 0u) ? width : height;
    f32 step = 0.0f;

    if (divisor != 0.0f) {
        step = extent / divisor;
    }
    if (4.0f > step) {
        step = 4.0f;
    }
    return step;
}

/* Moves the fill's leading edge toward the value (Math_LerpProgress) and places the opposite edge one step
 * behind it. The direction is the bar's style. */
static void move_bar_fill(u32 style, f32 step, f32 total, f32 elapsed,
                          f32 *left, f32 *top, f32 *right, f32 *bottom)
{
    if ((style & LIB_BEVEL_DIR_DOWN) != 0u) {
        *bottom = Math_LerpProgress(*bottom, *top + step, total, elapsed);
        *top = *bottom - step;
    } else if ((style & LIB_BEVEL_DIR_UP) != 0u) {
        *top = Math_LerpProgress(*top, *bottom - step, total, elapsed);
        *bottom = *top + step;
    } else if ((style & LIB_BEVEL_DIR_RIGHT) != 0u) {
        *right = Math_LerpProgress(*right, *left + step, total, elapsed);
        *left = *right - step;
    } else {
        *left = Math_LerpProgress(*left, *right - step, total, elapsed);
        *right = *left + step;
    }
}

/* Bevel around the bar; the gradient bit is the only style bit it keeps. */
static void draw_bar_bevel(LibWinItem *item, u32 color, f32 x0, f32 y0, f32 x1, f32 y1)
{
    Lib_DrawBevelBox(item->style & LIB_BEVEL_GRADIENT, color, x0, y0, x1, y1);
}

/* Draws a gauge, slider, scroll bar or progress bar in an item: the fill edge follows the item's value and a
 * bevel is drawn around it. LIB_ITEM_STYLE_BAR_BOX adds an inner box at the centre; LIB_ITEM_STYLE_DIAMOND_DOT
 * writes the bar rectangle back to rect. */
void Lib_WindowDrawItemBar(LibWinItem *item, f32 *rect)
{
    u32 style = item->style;
    u32 color = item->color;
    u32 type = item->type;
    f32 left = rect[0];
    f32 top = rect[1];
    f32 right = rect[2];
    f32 bottom = rect[3];
    f32 width = right - left;
    f32 height = bottom - top;
    f32 lerpFrom = left + 1.0f;
    f32 lerpTo = right + 1.0f;

    if (type == LIB_ITEM_BAR_GAUGE) {
        f32 current = *(f32 *)(uintptr_t)item->unknown_30;
        f32 rangeMin = *(f32 *)((u8 *)item + 0x88);
        f32 rangeMax = *(f32 *)((u8 *)item + 0xdc);

        if (current > rangeMin) {
            right = Math_LerpProgress(lerpFrom, lerpTo, rangeMax - rangeMin, current - rangeMin);
            draw_bar_bevel(item, color, left - 1.0f, top - 1.0f, right, bottom + 1.0f);
        }
    } else if (type == LIB_ITEM_BAR_SLIDER) {
        u32 value = *(u32 *)item->target;
        u32 rangeMin = *(u32 *)((u8 *)item + 0x80);
        u32 rangeMax = *(u32 *)((u8 *)item + 0xd4);

        if ((s32)value > (s32)rangeMin) {
            f32 total = (f32)(s32)(rangeMax - rangeMin);
            f32 elapsed = (f32)(s32)(value - rangeMin);

            right = Math_LerpProgress(lerpFrom, lerpTo, total, elapsed);
            draw_bar_bevel(item, color, left - 1.0f, top - 1.0f, right, bottom + 1.0f);
        }
    } else if (type == LIB_ITEM_SCROLLBAR) {
        u32 value = *(u32 *)item->target;
        u32 rangeMin = *(u32 *)((u8 *)item + 0x80);
        u32 rangeMax = *(u32 *)((u8 *)item + 0xd4);
        u32 range = rangeMax - rangeMin;
        s32 stepCount = Math_AbsInt((s32)(range + 1u));
        f32 step = bar_step_size(style, width, height, (f32)stepCount);
        f32 elapsed = (f32)(s32)(value - rangeMin);

        move_bar_fill(style, step, (f32)(s32)range, elapsed, &left, &top, &right, &bottom);
        draw_bar_bevel(item, color, left - 1.0f, top - 1.0f, right + 1.0f, bottom + 1.0f);
    } else if (type == LIB_ITEM_BAR_PROGRESS) {
        f32 rangeMin = *(f32 *)((u8 *)item + 0x88);
        f32 rangeMax = *(f32 *)((u8 *)item + 0xdc);
        f32 span = rangeMax - rangeMin;
        f32 current = *(f32 *)(uintptr_t)item->unknown_30;
        f32 magnitude = bar_abs(span + 1.0f);
        f32 step = bar_step_size(style, width, height, magnitude);
        f32 elapsed = current - rangeMin;

        move_bar_fill(style, step, span, elapsed, &left, &top, &right, &bottom);
        draw_bar_bevel(item, color, left - 1.0f, top - 1.0f, right + 1.0f, bottom + 1.0f);
    }

    style = item->style;
    if ((style & LIB_ITEM_STYLE_BAR_BOX) != 0u) {
        f32 centerX = sh4_fmac(0.5f, right - left, left);
        f32 centerY = sh4_fmac(0.5f, bottom - top, top);
        f32 x0 = centerX - 2.0f;
        f32 y0 = centerY - 2.0f;
        f32 x1 = centerX + 2.0f;
        f32 y1 = centerY + 2.0f;

        if (left + 3.0f > x0) {
            x0 = left + 3.0f;
        }
        if (top + 3.0f > y0) {
            y0 = top + 3.0f;
        }
        if (x1 > right - 3.0f) {
            x1 = right - 3.0f;
        }
        if (y1 > bottom - 3.0f) {
            y1 = bottom - 3.0f;
        }
        if (x1 > x0 && y1 > y0) {
            Lib_DrawBevelBox((style | LIB_BEVEL_SUNKEN) & LIB_BEVEL_STYLE_MASK, color, x0, y0, x1, y1);
        }
    }

    style = item->style;
    if ((style & LIB_ITEM_STYLE_DIAMOND_DOT) != 0u) {
        rect[0] = left;
        rect[1] = top;
        rect[2] = right;
        rect[3] = bottom;
    }
}
