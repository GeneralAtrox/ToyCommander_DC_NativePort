#include "game.h"

/* Draws the team icon of the unit that a viewport follows, offset from the HUD rectangle's (2, 3) corner. */
void Hud_DrawTeamIcon(Viewport *vp)
{
    Entity *followed;
    UnitExt *unit;
    s32 team;
    SpriteTexture *icon;
    f32 x;
    f32 y;

    followed = vp->followed;
    unit = followed->ext.unit;
    team = unit->team;
    if (team < 0 || team > 3) {
        return;
    }
    icon = Texture_Get(TEXTURE_ID_TEAM_ICON + (u32)team);
    x = vp->hud_rect[2] - 32.0f;
    y = vp->hud_rect[3] - 48.0f;
    Hud_DrawIconB(icon, x, y);
}
