#include "game.h"

/* Effect id for a weapon's launch at level 1..3, or 0 when the def has no launch effect. */
s32 WeaponDef_GetLaunchFx(const WeaponDef *def, s32 level)
{
    if (def == NULL) {
        return 0;
    }
    if (level < 1 || level > 3) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_LAUNCH_FX) == 0) {
        return 0;
    }
    return def->launch_fx[level - 1];
}
