#include "game.h"

/* Draws a HUD icon with the shared HUD polygon header, at the fixed 0.1002 depth layer. */
void Hud_DrawIconB(SpriteTexture *tex, f32 x, f32 y)
{
    Sprite_DrawAtLayer(&g_hudHeader, tex, x, y, 0.1002f);
}
