#include "game.h"

// Draws a sprite at a layer: the depth is the base depth for the texture (alpha or not) minus the layer.
s32 Sprite_DrawAtLayer(PvrPolyHeader *h, SpriteTexture *tex, f32 x, f32 y, f32 layer)
{
    f32 depth;

    if (tex == 0) {
        return 0;
    }

    if (Texture_HasAlpha(tex) == 0) {
        depth = g_spriteDepthNoAlpha;
    } else {
        depth = g_spriteDepthAlpha;
    }

    depth = depth - layer;
    return Sprite_DrawAt(h, tex, x, y, depth);
}
