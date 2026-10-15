#include "game.h"

// Draws an icon at the given layer using the shared HUD header.
void Hud_DrawIconAtLayer(SpriteTexture *tex, f32 x, f32 y, f32 layer)
{
    Sprite_DrawAtLayer(&g_hudHeader, tex, x, y, layer);
}
