#include "game.h"

/* Draws a texture as a square quad at (x, y) on the sprite depth layer, submitted through the shared HUD header.
 * Returns the texture width minus 3. */
f32 Hud_DrawImage(SpriteTexture *tex, f32 x, f32 y)
{
    PvrPolyHeader *header = &g_hudHeader;
    TaVertexPos corner;
    Vec2 uv;
    f32 width;
    f32 depth;
    f32 right;
    f32 bottom;
    f32 u_max;
    f32 v_max;

    if (tex == NULL) {
        return 0.0f;
    }

    width = tex->width;
    if (tex->has_alpha != 0) {
        depth = g_spriteDepthAlpha;
    } else {
        depth = g_spriteDepthNoAlpha;
    }
    /* Each layer sits 0.1 in front of the one before it. */
    depth = depth - 0.099999994f;
    right = x + width;
    bottom = y + width;

    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = tex;
    if (tex->has_alpha != 0) {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    }

    u_max = 1.0f;
    v_max = 1.0f;
    if ((header->tsp & PVR_TSP_FLIP_U) != 0) {
        u_max = 2.0f;
    }
    if ((header->tsp & PVR_TSP_FLIP_V) != 0) {
        v_max = 2.0f;
    }

    PvrHeader_Submit(header);

    corner.zero = 0.0f;
    corner.pos.x = x;
    corner.pos.y = y;
    corner.pos.z = depth;
    uv.x = 0.0f;
    uv.y = 0.0f;
    /* 0xe0000000: PCW of a vertex. */
    PvrVertex_WriteTex(&corner, &uv, 0xffffffffu, 0xff000000u, 0xe0000000u);

    PvrVertex_SendTex(right, y, depth, u_max, 0.0f, 0xffffffffu, 0xff000000u);
    PvrVertex_SendTex(x, bottom, depth, 0.0f, v_max, 0xffffffffu, 0xff000000u);
    PvrVertex_SendTexEnd(right, bottom, depth, u_max, v_max, 0xffffffffu, 0xff000000u);

    return width - 3.0f;
}
