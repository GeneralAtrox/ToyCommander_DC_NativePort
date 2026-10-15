#include "game.h"

/* Sets the step of a scroll item and, for a scroll bar, its min and max. The slider bar of the item id is used
 * when there is one, otherwise the scroll bar of that id. Items at +0x64 and +0xb8 are not declared by
 * LibWinItem: they gate the min and max writes. */
void Lib_WindowSetScrollRange(LibWindow *window, s32 itemId, s32 step, s32 min, s32 max)
{
    LibWinItem *item;
    u8 *itemBytes;
    u32 *scrollKind;
    u32 *rangeKind;

    item = Lib_WindowFindItemByType(window, itemId, LIB_ITEM_BAR_SLIDER);
    if (!item) {
        item = Lib_WindowFindItemByType(window, itemId, LIB_ITEM_SCROLLBAR);
    }
    if (!item) {
        return;
    }

    item->mask = (u32)step;

    itemBytes = (u8 *)item;
    scrollKind = (u32 *)(itemBytes + 0x64);
    if (*scrollKind != 0x20) {
        return;
    }

    *(s32 *)(itemBytes + 0x80) = min;

    rangeKind = (u32 *)(itemBytes + 0xb8);
    if (*rangeKind == 0x40) {
        *(s32 *)(itemBytes + 0xd4) = max;
    }
}
