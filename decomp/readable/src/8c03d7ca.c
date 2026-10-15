#include "game.h"

/* Raises the selected weapon slot of the player's unit by one level, up to WEAPON_LEVEL_MAX.
 * Does nothing when the unit has no weapon selected or the slot is already at its maximum. */
void Player_RaiseSelectedWeaponLevel(s32 player)
{
    Viewport *viewport = &g_viewports[player];
    Entity *entity = VIEWPORT_ENTITY(viewport);
    UnitExt *unit = ENTITY_UNIT(entity);
    WeaponSlot *slot;

    if (unit->weapon == -1) {
        return;
    }

    slot = &unit->slots[unit->weapon];
    if (slot->level >= WEAPON_LEVEL_MAX) {
        return;
    }

    slot->level += 1;
}
