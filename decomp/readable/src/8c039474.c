#include "game.h"

/* The beam record of a weapon at a level (1..WEAPON_LEVEL_MAX), or NULL when the weapon has no beam. */
const WeaponBeam *WeaponDef_GetBeam(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return NULL;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return NULL;
    }
    if ((def->flags & WEAPON_DEF_BEAM) == 0u) {
        return NULL;
    }
    return def->beam + (level - WEAPON_LEVEL_MIN);
}
