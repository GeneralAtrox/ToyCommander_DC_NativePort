#include "game.h"

/* Fires the unit's launchers that are due on this call. A launcher fires when its divisor and the unit's launcher
 * call count give its match value and the slot has ammo, or when weapon slot 1 is locked (then no ammo is used).
 * The first projectile of the call plays its launch sound. */
void Unit_FireLaunchers(Entity *unit, WeaponSlot *slot, Entity *target)
{
    UnitExt *ext = unit->ext.unit;
    UnitDef *def = ext->def;
    UnitSlots *slots;
    const u8 *launcher;
    s32 count;
    s32 i;
    s32 play_sound = 1;

    if (def == NULL) {
        return;
    }
    count = def->launcher_count;
    if (count == 0) {
        return;
    }
    slots = ext->slots_info;
    /* UnitGun records are 12 bytes (not declared): point, divisor, match value. */
    launcher = (const u8 *)def->launchers;
    for (i = 0; i < count; i++) {
        u32 mod_result = (u32)Shc_ModS32(*(const s32 *)(launcher + 0x04), slots->launcher_calls);

        if (mod_result == *(const u32 *)(launcher + 0x08)) {
            s32 ammo = slot->ammo;
            u32 slot1_locked = unit->state_flags & ENTITY_STATE_SLOT1_LOCKED;

            if (ammo > 0 || slot1_locked != 0) {
                if (slot1_locked == 0) {
                    slot->ammo = ammo - 1;
                }
                Projectile_Spawn(unit, *(const s32 *)launcher, slot, target, play_sound);
                play_sound = 0;
            }
        }
        launcher += 12;
    }
    slots->launcher_calls++;
}
