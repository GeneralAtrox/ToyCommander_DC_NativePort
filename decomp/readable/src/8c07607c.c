#include "game.h"

/* Selects entry index in the browser's list box and remembers it as the browser's selection.
 * Indices outside the list's entries are ignored. */
void Lib_FileBrowserSetSelection(LibFileBrowser *browser, s32 index)
{
    LibListView *list = browser->list;

    if (index < list->count) {
        Lib_ListBoxSetSelected(list, index);
        browser->selection = index;
    }
}
