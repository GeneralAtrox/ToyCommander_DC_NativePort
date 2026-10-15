#include "game.h"

/* Draws the meters of the unit this viewport sees, at the viewport's HUD origin. Group 9 scenes use the unit
 * definition's alternate meters and their own flag. */
void Hud_DrawViewportMeters(Viewport *vp)
{
    Entity *unit = VIEWPORT_ENTITY(vp);
    HudRect *hud = VIEWPORT_HUD(vp);
    UnitDef *def = UNIT_DEF(unit->ext.base);

    if (def == 0) {
        return;
    }
    if (g_sceneIsGroup9 != 0u) {
        if ((def->flags & UNIT_DEF_METERS_ALT) == 0u) {
            return;
        }
        Hud_DrawUnitMetersAlt(unit, def->meters_alt, hud->left, hud->top);
        return;
    }
    if ((def->flags & UNIT_DEF_METERS) == 0u) {
        return;
    }
    Hud_DrawUnitMeters(unit, def->meters, hud->left, hud->top);
}
