#include "game.h"

/* Draws an item with its custom drawer. The clip rectangle is set to the item's rectangle on screen first, and
 * the window's header is submitted after the drawer returns. */
void Lib_WindowDrawItemCustom(LibWindow *window, LibWinItem *item)
{
    LibWinItem *found;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    if (item->draw_fn == NULL) {
        return;
    }

    found = Lib_WindowFindItem(window, item->id);
    Lib_WindowItemGetRect(found, &x0, &y0, &x1, &y1);

    g_clipMinX = x0;
    g_clipMinY = y0;
    g_clipMaxX = x1;
    g_clipMaxY = y1;

    left = sh4_ftrc(g_clipMinX);
    top = sh4_ftrc(g_clipMinY);
    right = sh4_ftrc(g_clipMaxX);
    bottom = sh4_ftrc(g_clipMaxY);
    g_clipRectFn(left, top, right, bottom);

    item->draw_fn(window, item->id);

    PvrHeader_Submit(&g_pvrHeaders[PVR_HEADER_NO_DEPTH]);
}
