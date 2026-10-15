#include "game.h"

/* Sets the LIB_ITEM_STYLE_* bits in mask on the window item itemId (no-op if the item is not found). */
void Lib_WindowItemSetStyleBits(LibWindow *window, s32 itemId, u32 mask)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item != NULL) {
        item->style |= mask;
    }
}
