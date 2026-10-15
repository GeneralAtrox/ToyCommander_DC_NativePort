#include "game.h"

/* Draws the team icon of the viewport's unit, at the viewport's icon position moved left and up. Does nothing
 * when the unit's team is not one of the four teams. */
void Hud_DrawTeamIcon(Viewport *vp)
{
    Entity *unit;
    EntityExtBase *ext;
    s32 team;
    SpriteTexture *icon;
    f32 x;
    f32 y;

    unit = *(Entity **)((u8 *)vp + 0x84);
    ext = unit->ext.base;
    team = *(s32 *)((u8 *)ext + 0x124);
    if (team < 0 || team > 3) {
        return;
    }

    icon = Texture_Get(0x40000005u + (u32)team);
    x = *(f32 *)((u8 *)vp + 0x7c) - 32.0f;
    y = *(f32 *)((u8 *)vp + 0x80) - 48.0f;
    Hud_DrawIconB(icon, x, y);
}
