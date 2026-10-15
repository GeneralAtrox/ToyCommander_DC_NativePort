#include "game.h"

/* Draws the icon right-aligned at (x, y) with the right-HUD header. The layer is a small offset in front of the
 * base depth so the icon draws on top of the HUD behind it. */
void Hud_DrawIconRight(SpriteTexture *tex, f32 x, f32 y)
{
    Sprite_DrawRightAtLayer(&g_hudHeaderRight, tex, x, y, 0.1002f);
}
