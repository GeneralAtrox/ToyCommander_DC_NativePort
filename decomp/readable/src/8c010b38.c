#include "game.h"

/* Adds amount to the ammo of weapon slot 2, capped at WEAPON_AMMO_MAX. Returns 1 if ammo was added,
 * 0 if the unit is halted, has no weapon in slot 2, or slot 2 is already full. */
s32 Unit_AddAmmo2(Entity *unit, s32 amount)
{
    UnitExt *ext;
    WeaponSlot *slot;
    u32 ammo;

    if (unit->state_flags & ENTITY_STATE_HALTED) {
        return 0;
    }
    ext = ENTITY_UNIT(unit);
    slot = &ext->slots[2];
    if (slot->enabled == 0) {
        return 0;
    }
    if (slot->ammo >= WEAPON_AMMO_MAX) {
        return 0;
    }
    ammo = (u32)slot->ammo + (u32)amount;
    if ((s32)ammo > WEAPON_AMMO_MAX) {
        ammo = WEAPON_AMMO_MAX;
    }
    slot->ammo = (s32)ammo;
    return 1;
}
