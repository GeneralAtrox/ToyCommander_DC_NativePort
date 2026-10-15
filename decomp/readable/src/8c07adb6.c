#include "game.h"

/* Walks the window list from this window to the end (next links), then updates the items of each window
 * that Lib_WindowUpdateVisible reports as changed. */
void Lib_WindowsUpdateVisibility(LibWindow *window)
{
    s32 count;
    LibWinItem *items;

    if (window == NULL) {
        return;
    }

    Lib_WindowsUpdateVisibility(window->next);

    if (Lib_WindowUpdateVisible(window) == 0) {
        return;
    }

    count = window->item_count;
    items = window->items;
    while (count > 0) {
        Lib_WindowItemUpdateVisible(window, items);
        count--;
        items++;
    }
}
