#include "game.h"

/* Raises the level of each weapon slot 1..3 that has a weapon, up to WEAPON_LEVEL_MAX.
 * Slot 1 is skipped while it is locked. Returns 1 if any level was raised, else 0. */
s32 Unit_RaiseWeaponLevels(Entity *unit)
{
    UnitExt *ext;
    s32 raised = 0;
    s32 i;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    ext = ENTITY_UNIT(unit);
    for (i = 1; i < WEAPON_SLOT_COUNT; i++) {
        WeaponSlot *slot = &ext->slots[i];

        if (i == 1 && (unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0) {
            continue;
        }
        if (slot->enabled != 0 && slot->level < WEAPON_LEVEL_MAX) {
            slot->level++;
            raised = 1;
        }
    }
    return raised;
}
