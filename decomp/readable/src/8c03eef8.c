#include "game.h"

/* Draws the targeting display for one viewport, unless it has no unit, its HUD is off,
   the unit is unarmed, or the unit is halted. */
void Hud_DrawTargetingForView(s32 view)
{
    Viewport *vp = &g_viewports[view];
    Entity *unit = VIEWPORT_ENTITY(vp);

    if (unit == NULL) {
        return;
    }
    if (VIEWPORT_HUD_OFF(vp) != 0) {
        return;
    }
    if (Unit_IsUnarmed(unit) != 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return;
    }
    Hud_DrawTargeting(vp);
}
