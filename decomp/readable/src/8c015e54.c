#include "game.h"

/* Draws the HUD icon tex_id at (x, y), tinted with the team colour of unit. Does nothing without a unit. */
void Hud_DrawIconTeamColor(u32 tex_id, Entity *unit, f32 x, f32 y)
{
    EntityExtBase *ext;
    u32 team;
    u32 color;
    SpriteTexture *tex;

    if (unit == NULL) {
        return;
    }

    ext = unit->ext.base;
    /* Team index at ext + 0x124: not declared in s29.h, so read as a raw word. */
    team = *(u32 *)((u8 *)ext + 0x124);
    color = g_teamColors[team];

    tex = Texture_Get(tex_id);
    Sprite_DrawTintedAtLayer(&g_hudHeaderTinted, tex, color, x, y, 0.1002f);
}
