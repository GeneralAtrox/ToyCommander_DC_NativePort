#include "game.h"

/* The impact effect id of a weapon at a level (1..WEAPON_LEVEL_MAX), or 0 when the weapon has none. */
s32 WeaponDef_GetImpactFx(const WeaponDef *def, s32 level)
{
    const s32 *impact_fx;

    if (def == NULL) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN) {
        return 0;
    }
    if (level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_IMPACT_FX) == 0) {
        return 0;
    }
    impact_fx = def->impact_fx;
    return impact_fx[level - 1];
}
