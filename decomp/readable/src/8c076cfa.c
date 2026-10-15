#include "game.h"

/* Sets the entry count of the list box item itemId in window and lays the list out again. */
void Lib_ListBoxSetCount(LibWindow *window, s32 itemId, s32 count)
{
    LibWinItem *listItem;
    u8 *listData;
    LibWindow *savedWindow;
    s32 savedCount;

    savedWindow = window;
    savedCount = count;

    listItem = Lib_WindowFindItemByType(window, itemId, LIB_ITEM_LISTBOX);
    if (listItem == NULL) {
        return;
    }

    listData = (u8 *)listItem->data;
    if (listData == NULL) {
        return;
    }

    /* list data word at +0x0c holds the entry count; a negative count leaves it unchanged */
    if (count >= 0) {
        *(s32 *)(listData + 0xc) = count;
    }
    Lib_ListBoxLayout(window, listItem);
}
