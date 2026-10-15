#include "game.h"

/* The loop sound id of a weapon at a level (WEAPON_LEVEL_MIN..WEAPON_LEVEL_MAX), or 0 when it has none. */
s32 WeaponDef_GetLoopSound(const WeaponDef *def, s32 level)
{
    const s32 *loop_sound;

    if (def == NULL) {
        return 0;
    }
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_LOOP_SOUND) == 0) {
        return 0;
    }
    loop_sound = def->loop_sound;
    return loop_sound[level - WEAPON_LEVEL_MIN];
}
