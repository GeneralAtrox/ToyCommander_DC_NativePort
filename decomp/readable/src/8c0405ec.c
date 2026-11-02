#include "game.h"

/* Marks the units of the other players that this viewport can see: a team marker for a unit of the HUD team
 * in a team game, otherwise a cross in the unit's team colour. */
void Hud_DrawEnemyMarkers(Viewport *vp)
{
    s32 my_team = vp->followed->ext.unit->team;
    s32 i;

    PvrHeader_Submit(&g_pvrHeaders[4]);
    g_lineWidth = 3.0f * 0.5f;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *other = &g_viewports[i];
        Entity *unit;
        UnitExt *ext;
        Vec3 view_pos;
        ScreenPoint screen;
        s32 team;
        u32 color;

        if ((other->flags & VIEWPORT_ACTIVE) == 0)
            continue;
        if (other == vp)
            continue;
        if (vp->lock == (u32)(uintptr_t)other->followed)
            continue;
        unit = other->followed;
        ext = unit->ext.unit;
        if (unit->state_flags & ENTITY_STATE_HALTED)
            continue;
        if (ext->team == my_team)
            continue;
        if (Viewport_CanSeeEntity(vp, unit, 1000000000.0f) == 0)
            continue;

        Vec3_Transform(&view_pos, &g_viewTransform, &unit->body->xform.pos);
        Camera_ProjectPoint(&screen, &view_pos);
        team = ext->team;
        if (g_teamGame == 1 && team == g_hudTeam) {
            Hud_DrawTeamMarker(208, screen.x, screen.y);
            continue;
        }
        color = g_teamColors[team];
        Draw_Line2D(color, screen.x + -5.0f, screen.y + -5.0f, screen.x + 5.0f, screen.y + 5.0f);
        color = g_teamColors[team];
        Draw_Line2D(color, screen.x + 5.0f, screen.y + -5.0f, screen.x + -5.0f, screen.y + 5.0f);
    }

    g_lineWidth = 1.0f * 0.5f;
}
