#include "game.h"

/* Clears one item slot per HUD slot icon. Returns the slot just past the last one cleared. */
Entity **UnitSlots_InitItems(Entity **items, const HudSlotIcons *icons)
{
    s32 count = icons->count;
    s32 i = 0;

    while (i < count) {
        items[i] = NULL;
        i = i + 1;
    }
    return items + i;
}
