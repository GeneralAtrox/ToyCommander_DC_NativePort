#include "game.h"

/* An X in the team colour, 5 pixels out from a screen point. */
static void draw_team_cross(u32 color, f32 x, f32 y)
{
    Draw_Line2D(color, x - 5.0f, y - 5.0f, x + 5.0f, y + 5.0f);
    Draw_Line2D(color, x + 5.0f, y - 5.0f, x - 5.0f, y + 5.0f);
}

/* For each active viewport other than this one, marks the unit it sees (if it is on another team and in
 * front of the camera) on screen: a HUD team marker for the HUD team, otherwise a cross in its team colour. */
void Hud_DrawEnemyMarkers(Viewport *vp)
{
    Viewport *self = vp;
    s32 self_team = UNIT_TEAM(ENTITY_UNIT(VIEWPORT_ENTITY(self)));
    Viewport *vp_local;
    Entity *target;
    RigidBody *body;
    /* kept across viewports: Camera_ProjectPoint leaves x and y alone for a point behind the camera */
    ScreenPoint screen = { 0 };
    Vec3 view_pos;
    s32 team;
    s32 i;

    PvrHeader_Submit(&g_pvrHeaders[4]);
    g_lineWidth = 1.5f;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        vp_local = &g_viewports[i];
        if ((vp_local->flags & VIEWPORT_ACTIVE) == 0u) {
            continue;
        }
        if (vp_local == self) {
            continue;
        }
        target = VIEWPORT_ENTITY(vp_local);
        if (VIEWPORT_LOCK(self) == (u32)(uintptr_t)target) {
            continue;
        }
        if ((target->state_flags & ENTITY_STATE_HALTED) != 0u) {
            continue;
        }
        team = UNIT_TEAM(ENTITY_UNIT(target));
        if (team == self_team) {
            continue;
        }
        if (Viewport_CanSeeEntity(self, target, 1000000000.0f) == 0) {
            continue;
        }

        body = target->body;
        Vec3_Transform(&view_pos, &g_viewTransform, &body->xform.pos);
        Camera_ProjectPoint(&screen, &view_pos);

        /* the group 9 flag is the word at g_sceneIsGroup9 + 0x8 (not declared in game.h) */
        if (*(u32 *)((u8 *)&g_sceneIsGroup9 + 0x8u) == 1u && team == g_hudTeam) {
            Hud_DrawTeamMarker(208, screen.x, screen.y);
        } else {
            draw_team_cross(g_teamColors[team], screen.x, screen.y);
        }
    }

    g_lineWidth = 0.5f;
}
