#include "game.h"

/* The first item of the window with the given id and type, or NULL when no item matches. */
LibWinItem *Lib_WindowFindItemByType(LibWindow *window, s32 itemId, u32 type)
{
    LibWinItem *items;
    s32 count;
    s32 i;

    items = window->items;
    count = window->item_count;
    for (i = 0; i < count; i++) {
        if (items[i].id == itemId && items[i].type == type) {
            return &items[i];
        }
    }
    return NULL;
}
