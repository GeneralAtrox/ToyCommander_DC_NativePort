#include "game.h"

/* Returns the new start (x0 or y0) of a rectangle whose end lies past limit: it slides back by the overhang, but
 * never below 0. */
static f32 ClampStartToLimit(f32 start, f32 end, f32 limit)
{
    if (end > limit) {
        start = (limit - end) + start;
        if (start < 0.0f) {
            start = 0.0f;
        }
    }
    return start;
}

/* Moves a saved rectangle (x0, y0, x1, y1) to the origin (x0, y0), keeping its size. */
static void SetSavedRectOrigin(f32 *rect, f32 x0, f32 y0)
{
    f32 dx;
    f32 dy;

    dx = x0 - rect[0];
    rect[2] = rect[2] + dx;
    rect[0] = x0;

    dy = y0 - rect[1];
    rect[3] = rect[3] + dy;
    rect[1] = y0;
}

/* The number of font-sized cells (LIB_WINDOW_CELL_SCALE glyphs each) that fit in screenSize. */
static s32 CellCountForScreen(f32 screenSize, f32 glyphSize)
{
    return (s32)sh4_ftrc(screenSize / (glyphSize * (f32)LIB_WINDOW_CELL_SCALE));
}

/* Keeps every window on screen, updates its size limits from the font cell size, and keeps the
 * maximize item's saved rectangle on screen too (re-maximizing the window to apply it). */
void Lib_WindowsClampToScreen(void)
{
    LibWindow *window;
    LibWinItem *maximizeItem;
    f32 *savedRect;
    u32 savedStyle;
    f32 x0;
    f32 y0;

    for (window = g_libWindowList; window != NULL; window = window->next) {
        /* Edge placement is not applied while the window is moved. */
        savedStyle = window->style;
        window->style &= ~(u32)(LIB_WINDOW_STYLE_RIGHT | LIB_WINDOW_STYLE_BOTTOM);

        x0 = ClampStartToLimit(window->rect[0], window->rect[2], g_screenWidth);
        y0 = ClampStartToLimit(window->rect[1], window->rect[3], g_screenHeight);
        if (x0 != window->rect[0] || y0 != window->rect[1]) {
            Lib_WindowMoveTo(window, x0, y0);
        }

        window->style = savedStyle;

        if (window->state & LIB_WINDOW_STATE_AUTO_COLS) {
            window->size_limits[2] = CellCountForScreen(g_screenWidth, g_defaultFont.glyph_w);
        }
        if (window->state & LIB_WINDOW_STATE_AUTO_ROWS) {
            window->size_limits[3] = CellCountForScreen(g_screenHeight, g_defaultFont.glyph_h);
        }

        if (window->style & LIB_WINDOW_STYLE_MAXIMIZE) {
            maximizeItem = Lib_WindowFindItem(window, LIB_WINDOW_ID_MAXIMIZE);
            if (maximizeItem != NULL) {
                savedRect = (f32 *)maximizeItem->target;
                x0 = ClampStartToLimit(savedRect[0], savedRect[2], g_screenWidth);
                y0 = ClampStartToLimit(savedRect[1], savedRect[3], g_screenHeight);
                SetSavedRectOrigin(savedRect, x0, y0);

                (void)Lib_WindowUnmaximize(window);
                (void)Lib_WindowMaximize(window);
            }
        }
    }
}
