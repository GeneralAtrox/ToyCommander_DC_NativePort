#include "game.h"

/* Writes the screen rectangle of the window item with the given id into x0, y0, x1, y1. */
void Lib_WindowGetItemRectById(LibWindow *window, s32 itemId, f32 *x0, f32 *y0, f32 *x1, f32 *y1)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    Lib_WindowItemGetRect(item, x0, y0, x1, y1);
}
