#include "game.h"

/* The launch sound id of a weapon at a level (1..WEAPON_LEVEL_MAX), or 0 when the weapon has none. */
s32 WeaponDef_GetLaunchSound(const WeaponDef *def, s32 level)
{
    const s32 *sounds;

    if (def == NULL) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_LAUNCH_SOUND) == 0) {
        return 0;
    }
    sounds = def->launch_sound;
    return sounds[level - WEAPON_LEVEL_MIN];
}
