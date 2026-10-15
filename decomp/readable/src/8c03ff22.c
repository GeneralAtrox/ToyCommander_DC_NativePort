#include "game.h"

/* Returns the weapon the unit has selected if a live viewport is looking at it, otherwise -1. */
s32 Unit_GetPlayerWeapon(Entity *unit)
{
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *vp = &g_viewports[i];

        if ((vp->flags & VIEWPORT_ACTIVE_MASK) != 0 && VIEWPORT_ENTITY(vp) == unit) {
            return UNIT_WEAPON(ENTITY_UNIT(unit));
        }
    }
    return -1;
}
