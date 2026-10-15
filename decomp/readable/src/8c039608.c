#include "game.h"

/* The hit sound id for a weapon level (1..3), or 0 when the def is missing, the level is out of
 * range, or the def has no hit sound. */
s32 WeaponDef_GetHitSound(const WeaponDef *def, s32 level)
{
    const s32 *hit_sounds;

    if (def == NULL) {
        return 0;
    }
    if (level < 1 || level > 3) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_HIT_SOUND) == 0) {
        return 0;
    }
    hit_sounds = def->hit_sound;
    return hit_sounds[level - 1];
}
