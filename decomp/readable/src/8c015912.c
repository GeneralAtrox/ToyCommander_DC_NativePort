#include "game.h"

/* Draws a HUD icon at (x, y) with the shared HUD header, on the fixed HUD layer. */
void Hud_DrawIcon(SpriteTexture *tex, f32 x, f32 y)
{
    f32 layer = 0.1002f;

    Sprite_DrawAtLayer(&g_hudHeader, tex, x, y, layer);
}
