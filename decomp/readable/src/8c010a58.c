#include "game.h"

/* Raises the main weapon (slot 0) of a unit by one level. Returns 1 if it was raised, 0 if the unit is halted,
 * has no main weapon, or is already at the top level. */
s32 Unit_RaiseMainWeaponLevel(Entity *unit)
{
    WeaponSlot *slot;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    slot = &ENTITY_UNIT(unit)->slots[0];
    if (slot->enabled == 0) {
        return 0;
    }
    if (slot->level >= WEAPON_LEVEL_MAX) {
        return 0;
    }
    slot->level += 1;
    return 1;
}
