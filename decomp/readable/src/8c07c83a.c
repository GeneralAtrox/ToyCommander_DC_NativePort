#include "game.h"

/* Stores the min and max size of a window in cells. An axis whose maximum is exactly the number of cells that fit
 * the screen is marked automatic (the auto bits are recomputed on every call). */
void Lib_WindowSetSizeLimits(LibWindow *window, s32 minCols, s32 minRows, s32 maxCols, s32 maxRows)
{
    f32 cellWidth;
    f32 cellHeight;
    s32 colsFit;
    s32 rowsFit;

    window->size_limits[0] = minCols;
    window->size_limits[1] = minRows;
    window->size_limits[2] = maxCols;
    window->size_limits[3] = maxRows;

    window->state &= ~(u32)(LIB_WINDOW_STATE_AUTO_COLS | LIB_WINDOW_STATE_AUTO_ROWS);

    /* A window cell is two glyphs wide and high. */
    cellWidth = g_defaultFont.glyph_w * 2.0f;
    colsFit = sh4_ftrc(g_screenWidth / cellWidth);
    if (colsFit == maxCols) {
        window->state |= LIB_WINDOW_STATE_AUTO_COLS;
    }

    cellHeight = g_defaultFont.glyph_h * 2.0f;
    rowsFit = sh4_ftrc(g_screenHeight / cellHeight);
    if (rowsFit == maxRows) {
        window->state |= LIB_WINDOW_STATE_AUTO_ROWS;
    }
}
