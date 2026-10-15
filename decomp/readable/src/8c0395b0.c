#include "game.h"

/* The impact sound id for a weapon at a level (1..WEAPON_LEVEL_MAX), or 0 when the weapon has none. */
s32 WeaponDef_GetImpactSound(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_IMPACT_SOUND) == 0) {
        return 0;
    }
    return def->impact_sound[level - WEAPON_LEVEL_MIN];
}
