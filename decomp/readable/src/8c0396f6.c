#include "game.h"

/* The zone effect a weapon plays in the given material at the given level (1..3), or NULL when the weapon has
 * none for that material. */
const WeaponZoneLevel *WeaponDef_GetZoneFx(const WeaponDef *def, s32 material, s32 level)
{
    const WeaponZoneFx *fx;
    s32 index;

    if (def == NULL) {
        return NULL;
    }
    if (level < 1 || level > 3) {
        return NULL;
    }

    fx = def->zone_fx;
    for (index = 0; index < def->zone_fx_count; index++) {
        if (fx->material == material) {
            return &fx->levels[level - 1];
        }
        fx++;
    }
    return NULL;
}
