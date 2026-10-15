#include "game.h"

/* Draws a texture-sized sprite with its top-left corner at (x, y). Returns 0 if there is no texture to draw. */
s32 Sprite_DrawAt(PvrPolyHeader *h, SpriteTexture *tex, f32 x, f32 y, f32 depth)
{
    f32 width;

    if (tex == 0) {
        return 0;
    }

    width = Texture_GetWidth(tex);
    Sprite_DrawRect(h, tex, x, y, x + width, y + Texture_GetHeight(tex), depth);
    return 1;
}
