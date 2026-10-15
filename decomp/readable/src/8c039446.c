#include "game.h"

/* The smoke trail of a weapon at a level (1..WEAPON_LEVEL_MAX), or NULL when the weapon has no trail. */
const WeaponTrail *WeaponDef_GetTrail(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return NULL;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return NULL;
    }
    if ((def->flags & WEAPON_DEF_TRAIL) == 0) {
        return NULL;
    }
    return def->trail + (level - 1);
}
