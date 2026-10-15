#include "game.h"

/* Text id of menu item 1..MENU_ITEM_COUNT (the table is indexed by item number); 0 when out of range. */
s32 MenuItem_GetTextId(s32 index)
{
    if (index < 1) {
        return 0;
    }
    if (index > MENU_ITEM_COUNT) {
        return 0;
    }
    return g_menuItems[index].text_id;
}
