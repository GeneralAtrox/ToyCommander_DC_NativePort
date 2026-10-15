#include "game.h"

/* Returns the value of the window item with the given id, or 0 when the window has no such item. */
s32 Lib_WindowItemGetValue(LibWindow *window, s32 itemId)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);

    if (item == NULL) {
        return 0;
    }

    return item->value;
}
