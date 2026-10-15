#include "game.h"

/* Whether the point lies inside the window's screen rectangle (rect = left, top, right, bottom; edges included). */
static s32 Lib_WindowRectContains(const LibWindow *window, const s32 *point)
{
    f32 px = (f32)point[0];
    f32 py = (f32)point[1];

    if (window->rect[0] > px) {
        return 0;
    }
    if (px > window->rect[2]) {
        return 0;
    }
    if (window->rect[1] > py) {
        return 0;
    }
    if (py > window->rect[3]) {
        return 0;
    }
    return 1;
}

/* Returns the topmost window under (x, y): windows further up the list are tested first, closed ones are skipped. */
LibWindow *Lib_WindowFindAt(LibWindow *window, s32 x, s32 y)
{
    s32 point[2];
    LibWindow *hit;

    point[0] = x;
    point[1] = y;

    if (window == 0) {
        return 0;
    }

    if (window->next != 0) {
        hit = Lib_WindowFindAt(window->next, point[0], point[1]);
        if (hit != 0) {
            return hit;
        }
    }

    if ((window->style & LIB_WINDOW_STYLE_CLOSED) != 0) {
        return 0;
    }

    if (!Lib_WindowRectContains(window, point)) {
        return 0;
    }
    return window;
}
