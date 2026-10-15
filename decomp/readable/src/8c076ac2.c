#include "game.h"

/* Focuses the item itemId of a window, if the window has such an item and it can take focus. */
void Lib_WindowSetFocus(LibWindow *window, s32 itemId)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item == NULL) {
        return;
    }
    if ((item->style & LIB_ITEM_STYLE_FOCUSABLE) == 0) {
        return;
    }
    window->focus_id = itemId;
}
