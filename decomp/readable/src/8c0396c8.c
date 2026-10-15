#include "game.h"

/* The launch parameters of a weapon at a level (1..WEAPON_LEVEL_MAX), or NULL when the weapon
 * has no launch data or the level is out of range. */
const WeaponLaunch *WeaponDef_GetLaunch(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return NULL;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return NULL;
    }
    if ((def->flags & WEAPON_DEF_LAUNCH) == 0) {
        return NULL;
    }
    return def->launch + (level - WEAPON_LEVEL_MIN);
}
