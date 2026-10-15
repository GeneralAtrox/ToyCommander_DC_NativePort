#include "game.h"

/* Edge of a run of count grid cells that starts at start; each cell is 2 glyph sizes wide. */
static f32 grid_extent(f32 start, s32 count, f32 cell)
{
    return start + 2.0f * ((f32)count * cell);
}

/* Places an item on the window's grid: its top-left corner is offset from the window's top-left by col and row
 * cells (plus a 3-pixel margin), and it spans cols by rows cells. */
f32 Lib_WindowGridToRect(LibWindow *window, LibWinItem *item, s32 col, s32 row, s32 cols, s32 rows)
{
    FontSheet *font = &g_defaultFont;
    f32 cell_w = font->glyph_w;
    f32 cell_h = font->glyph_h;
    f32 left;
    f32 top;

    left = grid_extent(window->rect[0], col, cell_w) + 3.0f;
    item->rect[0] = left;
    top = grid_extent(window->rect[1], row, cell_h) + 3.0f;
    item->rect[1] = top;
    item->rect[2] = grid_extent(left, cols, cell_w);
    item->rect[3] = grid_extent(top, rows, cell_h);
    return 2.0f;
}
