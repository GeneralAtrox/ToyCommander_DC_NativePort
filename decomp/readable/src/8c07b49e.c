#include "game.h"

/* Draws every window in the list: keeps each window's CLOSED state in line with its style, marks the
 * list dirty when that changes, and draws the visible windows. Then resets the sprite depths. */
void Lib_WindowDrawAll(void)
{
    const u32 closed = LIB_WINDOW_STYLE_CLOSED;
    LibWindow *window = g_libWindowList;
    LibWindow *next;
    u32 style;
    u32 state;

    Lib_ClipRectPush();

    for (; window != NULL; window = next) {
        style = window->style;
        state = window->state;
        if (((style ^ state) & closed) != 0u) {
            if ((style & closed) == 0u) {
                window->state = state & ~closed;
            } else {
                window->state = state | closed;
            }
            g_libWindowsDirty = 1u;
        }

        if ((window->state & LIB_WINDOW_STATE_VISIBLE) != 0u) {
            sh4_set_r(14, sh4_r(14));
            (void)Lib_WindowDraw(window);
        }
        next = window->next;
    }

    Lib_ClipRectPop();

    g_spriteDepthNoAlpha = 9.9999994e-08f;
    g_spriteDepthAlpha = 0.9999999f;
}
