#include "game.h"

/* Draws a tinted sprite at a layer depth. The base depth depends on whether the texture has alpha. */
s32 Sprite_DrawTintedAtLayer(PvrPolyHeader *h, SpriteTexture *tex, u32 color, f32 x, f32 y, f32 layer)
{
    f32 baseDepth;
    f32 depth;

    if (tex == 0) {
        return 0;
    }
    if (Texture_HasAlpha(tex) != 0) {
        baseDepth = g_spriteDepthAlpha;
    } else {
        baseDepth = g_spriteDepthNoAlpha;
    }
    depth = baseDepth - layer;
    return (s32)Sprite_DrawTintedAt((PvrPolyHeader *)h, (SpriteTexture *)(uintptr_t)((s32)(uintptr_t)tex), color, x, y, depth);
}
