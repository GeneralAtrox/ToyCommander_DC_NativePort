#include "game.h"

/* True when the visible window 'above' has a screen rectangle that contains the rectangle of 'window'.
 * The comparisons are written this way so that a NaN coordinate behaves as in the original. */
static u32 Lib_WindowCoversVisible(const LibWindow *above, const LibWindow *window)
{
    if ((above->state & LIB_WINDOW_STATE_VISIBLE) == 0u) {
        return 0u;
    }
    if (above->rect[0] > window->rect[0]) {
        return 0u;
    }
    if (window->rect[2] > above->rect[2]) {
        return 0u;
    }
    if (above->rect[1] > window->rect[1]) {
        return 0u;
    }
    if (window->rect[3] > above->rect[3]) {
        return 0u;
    }
    return 1u;
}

/* Sets LIB_WINDOW_STATE_VISIBLE unless the window is closed or a visible window above it covers it.
 * Returns 1 when the window is visible. */
u32 Lib_WindowUpdateVisible(LibWindow *window)
{
    LibWindow *node;

    if ((window->style & LIB_WINDOW_STYLE_CLOSED) != 0u) {
        window->state &= ~LIB_WINDOW_STATE_VISIBLE;
        return 0u;
    }
    for (node = window->next; node != NULL; node = node->next) {
        if (Lib_WindowCoversVisible(node, window) != 0u) {
            window->state &= ~LIB_WINDOW_STATE_VISIBLE;
            return 0u;
        }
    }
    window->state |= LIB_WINDOW_STATE_VISIBLE;
    return 1u;
}
