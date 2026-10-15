#include "game.h"

/* FPSCR.DN=1: a denormal operand of a compare counts as a zero. */
static f32 flush_denormal(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* A visible window whose rectangle contains the item's rectangle. */
static u32 window_covers_item(LibWinItem *item, LibWindow *window)
{
    if ((window->state & LIB_WINDOW_STATE_VISIBLE) == 0) {
        return 0;
    }
    if (flush_denormal(window->rect[0]) > flush_denormal(item->rect[0])) {
        return 0;
    }
    if (flush_denormal(item->rect[2]) > flush_denormal(window->rect[2])) {
        return 0;
    }
    if (flush_denormal(window->rect[1]) > flush_denormal(item->rect[1])) {
        return 0;
    }
    if (flush_denormal(item->rect[3]) > flush_denormal(window->rect[3])) {
        return 0;
    }
    return 1;
}

/* Sets the item's visible bit: it is hidden when a visible window after 'window' in the list
 * (up to 'window' again) covers it. */
u32 Lib_WindowItemUpdateVisible(LibWindow *window, LibWinItem *item)
{
    /* The original stores the caller's r13 in its own stack frame. */
    u32 frame_word;
    u32 *frame_save;
    LibWindow *other;

    frame_save = &frame_word;
    *frame_save = sh4_r(13);

    if ((item->style & LIB_ITEM_STYLE_DISABLED) != 0) {
        item->state &= ~(u32)LIB_ITEM_STATE_VISIBLE;
        return 0;
    }

    for (other = window->next; other != NULL && other != window; other = other->next) {
        if (window_covers_item(item, other)) {
            item->state &= ~(u32)LIB_ITEM_STATE_VISIBLE;
            return 0;
        }
    }

    item->state |= LIB_ITEM_STATE_VISIBLE;
    return 1;
}
