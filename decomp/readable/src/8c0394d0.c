#include "game.h"

/* The expire effect id for a weapon level (1..3), or 0 when the weapon has none. */
s32 WeaponDef_GetExpireFx(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return 0;
    }
    if (level < 1 || level > 3) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_EXPIRE_FX) == 0) {
        return 0;
    }
    return def->expire_fx[level - 1];
}
