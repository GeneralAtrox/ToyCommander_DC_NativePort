#include "game.h"

/* Gives a window its new cell size (clamped to its size limits unless it has the client style) and moves it.
 * When relayoutFrame is set, the window's own items are laid out again on the new grid and its resize
 * callback runs. */
void Lib_WindowResize(LibWindow *window, s32 cols, s32 rows, s32 relayoutFrame)
{
    u32 savedStyle;
    s32 clientCol;
    s32 clientCols;
    s32 gridCol;
    s32 lastCol;

    if ((window->style & LIB_WINDOW_STYLE_CLIENT) == 0u) {
        if (cols < window->size_limits[0]) {
            cols = window->size_limits[0];
        }
        if (rows < window->size_limits[1]) {
            rows = window->size_limits[1];
        }
        if (cols > window->size_limits[2]) {
            cols = window->size_limits[2];
        }
        if (rows > window->size_limits[3]) {
            rows = window->size_limits[3];
        }
    }

    if (window->cols == cols && window->rows == rows) {
        return;
    }

    savedStyle = window->style;
    g_libWindowsDirty = 1u;
    /* Placement sees the style without its right and bottom edge bits; they are restored after. */
    window->style = savedStyle & ~(u32)(LIB_WINDOW_STYLE_RIGHT | LIB_WINDOW_STYLE_BOTTOM);
    window->cols = cols;
    window->rows = rows;
    Lib_WindowPlace(window, window->rect[0], window->rect[1]);
    window->style = savedStyle;

    if (relayoutFrame == 0) {
        return;
    }

    if (window->style & 0x40u) {
        clientCol = 0;
        clientCols = cols;
        if (window->style & LIB_WINDOW_STYLE_TITLE) {
            clientCol = 1;
            clientCols = cols - 1;
        }
        if (window->style & LIB_WINDOW_STYLE_CLOSE_BOX) {
            clientCols = clientCols - 1;
        }
        if (window->style & 0x4200u) {
            clientCols = clientCols - 1;
        }
        Lib_WindowItemSetGridRect(window, LIB_WINDOW_ID_CLIENT, clientCol, 0, clientCols, 1);
    }

    gridCol = cols - 1;
    if (window->style & LIB_WINDOW_STYLE_GRIP) {
        Lib_WindowItemSetGridRect(window, LIB_WINDOW_ID_GRIP, gridCol, rows - 1, 1, 1);
    }

    if (window->style & LIB_WINDOW_STYLE_CLOSE_BOX) {
        Lib_WindowItemSetGridRect(window, LIB_WINDOW_ID_CLOSE, gridCol, 0, 1, 1);
        cols = cols - 1;
    }

    lastCol = cols - 1;
    if (window->style & 0x200u) {
        Lib_WindowItemSetGridRect(window, LIB_WINDOW_ID_6, lastCol, 0, 1, 1);
    }
    if (window->style & LIB_WINDOW_STYLE_MAXIMIZE) {
        Lib_WindowItemSetGridRect(window, LIB_WINDOW_ID_MAXIMIZE, lastCol, 0, 1, 1);
    }

    if (window->resize_fn != NULL) {
        window->resize_fn(window);
    }
}
