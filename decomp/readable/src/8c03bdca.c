#include "game.h"

/* 1 when the unit's HUD slots hold at least as many items as its def has slot icons, else 0. */
u32 Unit_AreSlotsFull(Entity *unit)
{
    UnitExt *ext = ENTITY_UNIT(unit);
    UnitSlots *slots = ext->slots_info;
    HudSlotIcons *icons = ext->def->slot_icons;

    if ((s32)slots->unknown_1c >= icons->count) {
        return 1;
    }
    return 0;
}
