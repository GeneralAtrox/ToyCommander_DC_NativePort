#include "game.h"

/* The weapon's kind (WEAPON_KIND_*), or 0 if the def is NULL or has no kind. */
s32 WeaponDef_GetKind(const WeaponDef *def)
{
    if (def == NULL) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_KIND) == 0) {
        return 0;
    }
    return *def->kind;
}
