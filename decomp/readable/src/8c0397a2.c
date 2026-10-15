#include "game.h"

/* Aim icon texture id for a weapon at the given level, or 0 if the weapon has no aim icons. */
u32 WeaponDef_GetAimIcon(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_AIM_ICONS) == 0) {
        return 0;
    }
    return def->aim_icons[level - WEAPON_LEVEL_MIN];
}
