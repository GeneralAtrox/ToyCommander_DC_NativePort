#include "game.h"

/* FPSCR.DN=1: a denormal operand counts as a zero of the same sign. */
static f32 dn_zero(f32 x)
{
    if (x != 0.0f && x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

static f32 load_f32(const f32 *p)
{
    return dn_zero(*p);
}

/* Whether (x, y) lies in the rectangle {x0, y0, x1, y1}. Each test is a "not beyond" test, so a NaN never excludes. */
static s32 rect_has_point(const f32 *rect, f32 x, f32 y)
{
    if (load_f32(&rect[0]) > x) {
        return 0;
    }
    if (x > load_f32(&rect[2])) {
        return 0;
    }
    if (load_f32(&rect[1]) > y) {
        return 0;
    }
    if (y > load_f32(&rect[3])) {
        return 0;
    }
    return 1;
}

/* Index of the last enabled item under the mouse, LIB_WINDOW_HIT_NONE for a blank item (id -1), or
 * LIB_WINDOW_HIT_OUTSIDE when the mouse is outside the window. Items are tested from the top (last) one down. */
s32 Lib_WindowHitTestItem(LibWindow *window)
{
    LibWinItem *items;
    f32 mouse_x;
    f32 mouse_y;
    s32 index;

    if (window->item_count == 0) {
        return LIB_WINDOW_HIT_OUTSIDE;
    }

    mouse_x = load_f32(&g_mouseX);
    mouse_y = load_f32((const f32 *)((const u8 *)&g_mouseX + 4));
    if (!rect_has_point(window->rect, mouse_x, mouse_y)) {
        return LIB_WINDOW_HIT_OUTSIDE;
    }

    items = window->items;
    index = window->item_count - 1;
    if (index < 0) {
        return LIB_WINDOW_HIT_NONE;
    }

    for (; index >= 0; index--) {
        LibWinItem *item = &items[index];

        if ((item->style & LIB_ITEM_STYLE_DISABLED) != 0) {
            continue;
        }
        if (!rect_has_point(item->rect, mouse_x, mouse_y)) {
            continue;
        }
        if (item->id == -1) {
            return LIB_WINDOW_HIT_NONE;
        }
        return index;
    }

    return LIB_WINDOW_HIT_NONE;
}
