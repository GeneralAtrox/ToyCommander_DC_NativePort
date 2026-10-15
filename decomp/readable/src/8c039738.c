#include "game.h"

/* Returns the HUD icon texture id of a weapon at the given level (1..WEAPON_LEVEL_MAX),
 * or 0 if the level is out of range, there is no weapon, or the weapon has no icons. */
u32 WeaponDef_GetIcon(const WeaponDef *def, s32 level)
{
    const u32 *icons;

    if (!def) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_ICONS) == 0) {
        return 0;
    }
    icons = def->icons;
    return icons[level - WEAPON_LEVEL_MIN];
}
