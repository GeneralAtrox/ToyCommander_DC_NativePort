#include "game.h"

/* Selects a radio item: for every other value item of the window whose bit in item->radio_group is set (bit
 * n for the n-th value item), its bits are cleared. Then the item's own bits are set, or cleared when its style
 * has LIB_ITEM_STYLE_INVERT_VALUE. */
void Lib_WindowRadioSelect(LibWindow *window, LibWinItem *item)
{
    u32 group_mask = item->radio_group;
    LibWinItem *items = window->items;
    s32 count = window->item_count;
    s32 i;

    for (i = 0; i < count; i++) {
        LibWinItem *other = &items[i];

        if (other->type == LIB_ITEM_VALUE) {
            if (other->id != item->id && (group_mask & 1) != 0) {
                u32 *bits = (u32 *)other->target;

                *bits &= ~other->mask;
            }
            group_mask = group_mask >> 1;
        }
    }

    if ((item->style & LIB_ITEM_STYLE_INVERT_VALUE) == 0) {
        u32 *bits = (u32 *)item->target;

        *bits |= item->mask;
    } else {
        u32 *bits = (u32 *)item->target;

        *bits &= ~item->mask;
    }
}
