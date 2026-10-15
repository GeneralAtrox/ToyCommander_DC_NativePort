#include "game.h"

/* Sets the two colours of a window item. The colours follow the item's current
 * colours: each colour field that still shows the old value is updated too. */
void Lib_WindowItemSetColors(LibWindow *window, s32 itemId, u32 color1, u32 color2)
{
    LibWinItem *item;

    item = Lib_WindowFindItem(window, itemId);
    if (item == NULL) {
        return;
    }

    if (item->color == item->color_normal) {
        item->color_normal = color1;
    }

    if (item->color2 == item->color2_normal) {
        item->color2_normal = color2;
    }

    item->color = color1;
    item->color2 = color2;
}
