#include "game.h"

/* The fire rate of a weapon at a level (1..3), or NULL when the level has none. */
const WeaponFireRate *WeaponDef_GetFireRate(const WeaponDef *def, s32 level)
{
    u32 level_flag;

    if (def == NULL) {
        return NULL;
    }
    if (level < 1 || level > 3) {
        return NULL;
    }

    switch (level) {
    case 1:
        level_flag = WEAPON_DEF_FIRE_RATE_1;
        break;
    case 2:
        level_flag = WEAPON_DEF_FIRE_RATE_2;
        break;
    default:
        level_flag = WEAPON_DEF_FIRE_RATE_3;
        break;
    }

    if ((def->flags & level_flag) == 0) {
        return NULL;
    }
    return def->fire_rate[level - 1];
}
