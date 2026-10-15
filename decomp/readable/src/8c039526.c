#include "game.h"

/* Lifetime in ticks of a weapon at level 1..3; 0 when the def is missing, the level is out of range, or the
 * def has no lifetime table. */
s32 WeaponDef_GetLifetime(const WeaponDef *def, s32 level)
{
    const s32 *lifetimes;

    if (def == 0) {
        return 0;
    }
    if (level < 1 || level > 3) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_LIFETIME) == 0) {
        return 0;
    }
    lifetimes = def->lifetime;
    return lifetimes[level - 1];
}
