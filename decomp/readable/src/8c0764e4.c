#include "game.h"

/* Window key handler of a file browser: follows the selection of the pressed list box, and opens
 * the browser's selected entry when the list box reports a press. */
void Lib_FileBrowserOnEvent(LibWindow *window, s32 key)
{
    LibWinItem *pressed;
    LibWinItem *listItem;
    LibFileBrowser *browser;

    (void)key;

    pressed = g_libPressedItem;
    if (pressed == NULL) {
        return;
    }
    if (pressed->type != LIB_ITEM_LISTBOX) {
        return;
    }
    listItem = (LibWinItem *)pressed->data;
    if (listItem == NULL) {
        return;
    }
    browser = (LibFileBrowser *)(uintptr_t)listItem->extra;
    if (browser == NULL) {
        return;
    }

    if ((window->events & LIB_WINDOW_EVENT_LIST_SELECT) != 0u) {
        window->events |= LIB_WINDOW_EVENT_BROWSER_SELECT;
    }
    if ((window->events & LIB_WINDOW_EVENT_LIST_PRESS) != 0u) {
        if ((u32)browser->selection == listItem->type) {
            if (Lib_FileBrowserOpenSelected(browser) == 0) {
                window->events |= LIB_WINDOW_EVENT_FILE_CHOSEN;
            }
        }
    }
    browser->selection = (s32)listItem->type;
}
