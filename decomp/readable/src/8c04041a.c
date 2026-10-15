#include "game.h"

/* Clears the viewport's lock when its unit is halted. Otherwise, unless the unit is unarmed, updates the lock. */
void Viewport_UpdateLockOnForView(s32 view)
{
    Viewport *vp = &g_viewports[view];
    Entity *unit = VIEWPORT_ENTITY(vp);

    if (unit == 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0u) {
        VIEWPORT_LOCK(vp) = 0u;
        return;
    }
    if (Unit_IsUnarmed(unit) != 0) {
        return;
    }
    Viewport_UpdateLockOn(vp);
}
