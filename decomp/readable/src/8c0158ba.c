#include "game.h"

/* Draws tex centred on (x, y). Depth comes from the alpha or no-alpha sprite depth, pulled
 * slightly forward by 0.1002 so the sprite sorts in front of the layer behind it. */
s32 Sprite_DrawTintedCentered(PvrPolyHeader *h, SpriteTexture *tex, u32 color, f32 x, f32 y)
{
    f32 width;
    f32 height;
    f32 depth;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (tex == 0) {
        return 0;
    }
    if (Texture_HasAlpha(tex)) {
        depth = g_spriteDepthAlpha;
    } else {
        depth = g_spriteDepthNoAlpha;
    }
    depth = depth - 0.1002f;

    width = Texture_GetWidth(tex);
    height = Texture_GetHeight(tex);
    left = x - width * 0.5f;
    top = y - height * 0.5f;
    right = left + width;
    bottom = top + height;

    Sprite_DrawRectTinted((PvrPolyHeader *)h, (SpriteTexture *)(uintptr_t)((s32)(uintptr_t)tex), color, left, top, right, bottom, depth);
    return 1;
}
