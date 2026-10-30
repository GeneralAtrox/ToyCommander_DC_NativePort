#include "game.h"

/* Draws the icon tex_id tinted by color, through the shared tinted HUD header, at a fixed layer. */
void Hud_DrawIconTinted(u32 tex_id, u32 color, f32 x, f32 y)
{
    /* Not a parameter of the draw call: the caller's r7 is advanced by the draw call's own amount. */
    u32 caller_r7;
    SpriteTexture *tex;

    caller_r7 = sh4_r(7);
    tex = Texture_Get(tex_id);
    Sprite_DrawTintedAtLayer(&g_hudHeaderTinted, tex, color, x, y, 0.1002f);
    sh4_set_r(7, caller_r7 + sh4_r(7));
}
