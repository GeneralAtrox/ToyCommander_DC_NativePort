#include "game.h"

/* Draws one sprite as a textured quad using the shared sprite header. The header's texture, alpha and
 * flip settings come from tex, and the quad's depth comes from the sprite depth minus a small bias. */
void Sprite_DrawTextured(const SpriteInst *sprite, SpriteTexture *tex, u32 rgb)
{
    PvrPolyHeader *header = &g_spriteHeader;
    UvRect *uv;
    ColorRgbF color;
    f32 base_depth;
    f32 depth;

    header->pcw = (header->pcw & ~PVR_PCW_COLTYPE_MASK) | PVR_PCW_COLTYPE_FLOAT;
    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = tex;

    if (Texture_HasAlpha(tex) == 0) {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
        base_depth = g_spriteDepthNoAlpha;
    } else {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
        base_depth = g_spriteDepthAlpha;
    }
    depth = base_depth - 0.1002f;

    uv = g_spriteUvRect;
    uv->u0 = 0.0f;
    uv->v0 = 0.0f;
    uv->u1 = (header->tsp & PVR_TSP_FLIP_U) == 0 ? 1.0f : 2.0f;
    uv->v1 = (header->tsp & PVR_TSP_FLIP_V) == 0 ? 1.0f : 2.0f;

    Color_UnpackRgb(rgb, &color);
    PvrHeader_Submit(header);
    Sprite_DrawQuad(sprite, g_spriteUvRect, &color, 100.0f, 1.0f, depth);
}
