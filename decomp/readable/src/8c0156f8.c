#include "game.h"

/* Draws a texture so that its right edge lands on x. Alpha textures use a different depth base. */
s32 Sprite_DrawRightAtLayer(PvrPolyHeader *h, SpriteTexture *tex, f32 x, f32 y, f32 layer)
{
    f32 width;
    f32 left;
    f32 depthBase;
    f32 depth;

    if (tex == 0) {
        return 0;
    }

    width = Texture_GetWidth(tex);
    left = x - width;

    if (Texture_HasAlpha(tex)) {
        depthBase = g_spriteDepthAlpha;
    } else {
        depthBase = g_spriteDepthNoAlpha;
    }
    depth = depthBase - layer;

    return Sprite_DrawAt(h, tex, left, y, depth);
}
