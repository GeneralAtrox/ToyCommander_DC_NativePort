#include "game.h"

/* Adds ammo to the unit's second weapon slot, capped at WEAPON_AMMO_MAX. Returns 0 when nothing is added. */
s32 Unit_AddAmmo1(Entity *unit, s32 amount)
{
    WeaponSlot *slot;
    s32 ammo;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    if ((unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0) {
        return 0;
    }

    slot = &ENTITY_UNIT(unit)->slots[1];
    if (slot->enabled == 0) {
        return 0;
    }
    if (slot->ammo >= WEAPON_AMMO_MAX) {
        return 0;
    }

    /* Unsigned add so a huge amount wraps instead of overflowing a signed int. */
    ammo = (s32)((u32)slot->ammo + (u32)amount);
    slot->ammo = ammo;
    if (ammo > WEAPON_AMMO_MAX) {
        slot->ammo = WEAPON_AMMO_MAX;
    }
    return 1;
}
