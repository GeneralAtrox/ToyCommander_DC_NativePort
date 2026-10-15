#include "game.h"

/* Returns the first item of the window whose id is itemId, or NULL when no item has it. */
LibWinItem *Lib_WindowFindItem(LibWindow *window, s32 itemId)
{
    LibWinItem *item;
    s32 remaining;

    remaining = window->item_count;
    item = window->items;
    while (remaining > 0) {
        if (item->id == itemId) {
            return item;
        }
        remaining--;
        item++;
    }
    return 0;
}
