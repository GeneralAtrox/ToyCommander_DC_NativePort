#include "game.h"

/* The tracer reach for a weapon level (levels 1..3). Without a range table, or for a bad level, the default reach. */
f32 WeaponDef_GetRange(const WeaponDef *def, s32 level)
{
    if (def == NULL || level < 1 || level > 3) {
        return WEAPON_RANGE_DEFAULT;
    }
    if ((def->flags & WEAPON_DEF_RANGE) == 0) {
        return WEAPON_RANGE_DEFAULT;
    }
    return def->range[level - 1];
}
