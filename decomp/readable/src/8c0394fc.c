#include "game.h"

/* The damage table of a weapon for its level (1..3), or NULL when the weapon
 * has no damage or the level is out of range. */
const WeaponDamage *WeaponDef_GetDamage(const WeaponDef *def, s32 level)
{
    const WeaponDamage *levels;

    if (def == NULL) {
        return NULL;
    }
    if (level < 1 || level > 3) {
        return NULL;
    }
    if ((def->flags & WEAPON_DEF_DAMAGE) == 0) {
        return NULL;
    }
    levels = def->damage;
    return &levels[level - 1];
}
