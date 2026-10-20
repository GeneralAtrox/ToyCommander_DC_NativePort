#include "game.h"

/* Draws a unit. A player's unit that a viewport follows is not redrawn when that viewport has its HUD off and
 * no camera mount is in use; otherwise the unit's default values are copied and its body is drawn. */
void Unit_Draw(Entity *unit)
{
    UnitExt *ext;
    s32 view;
    Viewport *vp;

    ext = ENTITY_UNIT(unit);
    if (ext->meter_shown != 0 && (unit->state_flags & ENTITY_STATE_PLAYER) != 0) {
        view = g_currentView;
        if (view >= 0) {
            vp = &g_viewports[view];
            if (vp->hud_off == 0 && vp->followed == unit && ext->cam_index == 0) {
                return;
            }
        }
    }

    Unit_CopyDefValues(unit);
    sh4_set_fr(12, sh4_fr(12));
    sh4_set_fr(13, sh4_fr(13));
    sh4_set_fr(14, sh4_fr(14));
    Entity_DrawBody(unit);
}
