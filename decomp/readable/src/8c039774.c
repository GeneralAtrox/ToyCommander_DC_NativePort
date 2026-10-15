#include "game.h"

/* The alternate icon texture id of a weapon at a level, or 0 when the weapon has no alternate icons or the
 * level is out of range. */
u32 WeaponDef_GetIconAlt(const WeaponDef *def, s32 level)
{
    if (!def) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_ICONS_ALT) == 0) {
        return 0;
    }
    return def->icons_alt[level - 1];
}
