#include "game.h"

/* Draws a HUD sprite centred on (x, y) in front of the other layers. The depth comes from the global base
 * depth for the texture's alpha mode, minus a small layer offset. A NULL texture draws nothing. */
s32 Sprite_DrawCenteredFront(PvrPolyHeader *h, SpriteTexture *tex, f32 x, f32 y)
{
    u32 has_alpha;
    f32 depth;

    if (tex == NULL) {
        return 0;
    }

    has_alpha = Texture_HasAlpha(tex);
    if (has_alpha == 0) {
        depth = g_spriteDepthNoAlpha;
    } else {
        depth = g_spriteDepthAlpha;
    }
    depth = depth - 0.1002f;

    sh4_set_r(14, sh4_r(14));
    return Sprite_DrawCentered(h, tex, x, y, depth);
}
