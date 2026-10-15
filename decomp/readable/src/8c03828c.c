#include "game.h"

/* Draws a unit. A unit that is the followed unit of the current view, with its fuel meter shown and the camera
 * word at 0x2b8 clear, is skipped. Otherwise its defaults are reset and its body is drawn. */
void Unit_Draw(Entity *unit)
{
    UnitExt *ext;
    s32 view_index;
    Viewport *view;

    ext = ENTITY_UNIT(unit);
    if (ext->meter_shown != 0 && (unit->state_flags & ENTITY_STATE_PLAYER) != 0) {
        view_index = g_currentView;
        if (view_index >= 0) {
            view = &g_viewports[view_index];
            if (view->hud_off == 0 && view->followed == unit && *(s32 *)((u8 *)ext + 0x2b8) == 0) {
                return;
            }
        }
    }

    Unit_CopyDefValues(unit);

    /* Entity_DrawBody reads fr12..fr15 */
    sh4_set_fr(12, sh4_fr(12));
    sh4_set_fr(13, sh4_fr(13));
    sh4_set_fr(14, sh4_fr(14));
    Entity_DrawBody(unit);
}
