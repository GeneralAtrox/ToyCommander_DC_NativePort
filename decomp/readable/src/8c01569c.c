#include "game.h"

/* Draws a tinted sprite at a layer depth. The base depth depends on whether the texture has alpha. */
s32 Sprite_DrawTintedAtLayer(PvrPolyHeader *h, SpriteTexture *tex, u32 color, f32 x, f32 y, f32 layer)
{
    f32 baseDepth;
    f32 depth;
    s32 result;
    u32 fourthArg;

    if (tex == 0) {
        return 0;
    }
    /* r7 as the caller left it; the sprite draw adds its own amount to it. */
    fourthArg = sh4_r(7);
    if (Texture_HasAlpha(tex) != 0) {
        baseDepth = g_spriteDepthAlpha;
    } else {
        baseDepth = g_spriteDepthNoAlpha;
    }
    depth = baseDepth - layer;
    result = Sprite_DrawTintedAt(h, tex, color, x, y, depth);
    /* sh4_r(7) after the draw is the amount it added to r7; the caller gets the sum. */
    sh4_set_r(7, fourthArg + sh4_r(7));
    return result;
}
