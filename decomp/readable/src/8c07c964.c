#include "game.h"

/* Places the window at (x, y), then moves its items by the same offset. The window's move hook, if set, is
 * called last with the leftover item count as its second argument. */
void Lib_WindowMoveTo(LibWindow *window, f32 x, f32 y)
{
    f32 old_x;
    f32 old_y;
    f32 dx;
    f32 dy;
    s32 remaining;
    LibWinItem *item;

    old_x = window->rect[0];
    old_y = window->rect[1];

    Lib_WindowPlace(window, x, y);

    if (window->rect[0] == old_x && window->rect[1] == old_y) {
        return;
    }

    g_libWindowsDirty = 1u;
    dx = window->rect[0] - old_x;
    dy = window->rect[1] - old_y;

    remaining = window->item_count;
    item = window->items;
    while (remaining > 0) {
        item->rect[0] = item->rect[0] + dx;
        item->rect[1] = item->rect[1] + dy;
        item->rect[2] = item->rect[2] + dx;
        item->rect[3] = item->rect[3] + dy;
        item++;
        remaining--;
    }

    if (window->state & LIB_WINDOW_STATE_FILE_DIALOG) {
        FileDlg_UpdateRects(window);
    }

    if (window->move_fn == NULL) {
        return;
    }
    /* The hook gets the window, the leftover item count, 1 and 0 in r4..r7, then x and y in fr4 and fr5. */
    ((void (*)(LibWindow *, s32, u32, u32, f32, f32))window->move_fn)(window, remaining, 1u, 0u, x, y);
}
