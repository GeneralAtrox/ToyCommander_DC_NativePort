#include "game.h"

/* The first slot at or after from that holds an item, or UNIT_SLOT_NONE. */
static s32 Unit_FindItemSlot(Entity **items, s32 from, s32 slotCount)
{
    s32 i;

    for (i = from; i < slotCount; i++) {
        if (items[i] != NULL) {
            return i;
        }
    }
    return UNIT_SLOT_NONE;
}

/* Moves the unit's selected item slot on to the next filled slot, wrapping to the first one at the end.
 * A unit holding exactly one item has nothing to cycle through. */
void Unit_SelectNextItem(Entity *carrier)
{
    UnitExt *unit = ENTITY_UNIT(carrier);
    UnitSlots *slots = unit->slots_info;
    s32 slotCount;
    s32 next;
    s32 found;

    if (UNIT_SLOTS_ITEM_COUNT(slots) == 1) {
        return;
    }

    slotCount = unit->def->slot_icons->count;
    if (slots->selected == slotCount - 1) {
        next = 0;
    } else {
        next = slots->selected + 1;
    }

    found = Unit_FindItemSlot(slots->items, next, slotCount);
    if (found == UNIT_SLOT_NONE) {
        found = Unit_FindItemSlot(slots->items, 0, slotCount);
    }
    slots->selected = found;
}
