#include "game.h"

/* Gives the window item found by itemId the new id; does nothing when no such item is found. */
void Lib_WindowItemSetId(LibWindow *window, s32 itemId, s32 newId)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item != 0) {
        item->id = newId;
    }
}
