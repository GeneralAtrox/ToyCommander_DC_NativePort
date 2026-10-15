#include "game.h"

/* Sets the value of the window item with the given id, if the window has such an item. */
void Lib_WindowItemSetValue(LibWindow *window, s32 itemId, s32 value)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item != NULL) {
        item->value = value;
    }
}
