#include "game.h"

/* Clears the given style bits on the item with itemId in window, if the item exists. */
void Lib_WindowItemClearStyleBits(LibWindow *window, s32 itemId, u32 mask)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item != NULL) {
        item->style &= ~mask;
    }
}
