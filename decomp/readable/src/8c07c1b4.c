#include "game.h"

/* Calls the window's event function with no item when the window asks for notifications. */
static void notify_window(LibWindow *window, s32 no_item)
{
    if ((window->style & LIB_WINDOW_STYLE_NOTIFY) == 0u) {
        return;
    }
    if (window->event_fn == NULL) {
        return;
    }
    window->event_fn(window, no_item);
}

/* The mouse hit comes back as a word: keep its bits, not a float-to-int conversion. */
static s32 track_mouse_hit(LibWindow *window)
{
    union {
        f32 value;
        s32 hit;
    } ret;

    ret.value = Lib_WindowTrackMouse(window);
    return ret.hit;
}

/* Handles the input of a window and of the windows linked below it. Returns the hit item id, or -2 when
 * nothing was hit. */
s32 Lib_WindowsHandleInput(LibWindow *window)
{
    const s32 no_item = -2;
    s32 result = no_item;
    s32 hit;
    LibWinItem *item;

    if (window == NULL) {
        return result;
    }
    if (window->next != NULL) {
        result = Lib_WindowsHandleInput(window->next);
    }
    if ((window->style & LIB_WINDOW_STYLE_CLOSED) != 0u) {
        return result;
    }
    if (result != no_item) {
        notify_window(window, no_item);
        return result;
    }

    hit = track_mouse_hit(window);
    result = hit;
    if (window == g_libWindowTop) {
        result = Lib_WindowTopHitFilter(window, result);
    }
    if (result != no_item) {
        g_libActiveWindow = window;
        if (result >= 0) {
            item = Lib_WindowFindItem(window, result);
            if (item != NULL && (item->style & LIB_ITEM_STYLE_FOCUSABLE) != 0u) {
                window->focus_id = result;
            }
            g_libPressedItem = item;
            Lib_WindowDispatchKey(window, result);
        }
    }
    if ((window->state & LIB_WINDOW_STATE_FILE_DIALOG) != 0u) {
        result = FileDlg_WindowProc(window, result);
    }
    if (hit == no_item) {
        notify_window(window, no_item);
    }
    return result;
}
