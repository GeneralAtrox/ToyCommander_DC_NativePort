#include "game.h"

/* Takes the carrier's selected item out of its HUD slot and places it in the world. A failed placement plays the
 * fail sound. A successful one plays the unload sound, but only when the slot has a load sound (the load sound
 * is the test; the unload sound is what plays). */
void Unit_UnloadItem(Entity *carrier)
{
    UnitExt *unit;
    UnitDef *def;
    HudSlotIcons *icons;
    UnitSlots *slots;
    Entity **itemSlot;
    Entity *item;
    EntityExtBase *itemExt;
    RigidBody *body;
    s32 placed;
    s32 count;
    s32 i;

    unit = ENTITY_UNIT(carrier);
    def = UNIT_DEF(unit);
    icons = def->slot_icons;
    slots = UNIT_SLOTS(unit);
    if (UNIT_SLOTS_ITEM_COUNT(slots) == 0) {
        return;
    }

    itemSlot = slots->items + slots->selected;
    item = *itemSlot;
    itemExt = item->ext.base;
    body = carrier->body;

    placed = Unit_PlaceUnloadedItem(carrier, item);
    if (placed == 0) {
        if (icons->fail_sound > 0) {
            Entity_PlaySoundAt(carrier, icons->fail_sound, &body->xform.pos);
        }
        return;
    }

    if (icons->load_sound > 0) {
        Entity_PlaySoundAt(carrier, icons->unload_sound, &body->xform.pos);
    }

    ENTITY_EXT_IN_SLOT(itemExt) = 0;
    *itemSlot = NULL;
    slots->selected = UNIT_SLOT_NONE;
    UNIT_SLOTS_ITEM_COUNT(slots) -= 1;

    count = icons->count;
    for (i = 0; i < count; i++) {
        if (slots->items[i] != NULL) {
            slots->selected = i;
            return;
        }
    }
}
