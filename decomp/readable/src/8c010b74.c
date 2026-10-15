#include "game.h"

/* Adds ammo to the third weapon slot of a unit, capped at 99. Returns 0 and changes nothing when the unit is
 * halted or the slot is not enabled or already full. */
s32 Unit_AddAmmo3(Entity *unit, s32 amount)
{
    u8 *slot;
    u32 *ammo;
    u32 *enabled;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    /* The ammo slot is in the unit's kind data at 0x298; its fields are not in the headers yet. */
    slot = (u8 *)unit->ext.base + 0x298;
    ammo = (u32 *)(slot + 0x14);
    enabled = (u32 *)(slot + 0x18);

    if (*enabled == 0) {
        return 0;
    }
    if ((s32)*ammo >= 99) {
        return 0;
    }

    *ammo += (u32)amount;
    if ((s32)*ammo > 99) {
        *ammo = 99;
    }
    return 1;
}
