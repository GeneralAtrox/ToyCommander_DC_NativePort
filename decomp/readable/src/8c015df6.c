#include "game.h"

/* Draws the icon tex_id tinted by color, through the shared tinted HUD header, at a fixed layer. */
void Hud_DrawIconTinted(u32 tex_id, u32 color, f32 x, f32 y)
{
    SpriteTexture *tex;

    tex = Texture_Get(tex_id);
    Sprite_DrawTintedAtLayer(&g_hudHeaderTinted, tex, color, x, y, 0.1002f);
}
