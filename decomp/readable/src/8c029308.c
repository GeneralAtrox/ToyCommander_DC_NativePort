#include "game.h"

/* Sends one textured vertex: its position at (x, y, z) and its texture coordinates (u, v). */
static void Menu_WriteSpriteCorner(f32 x, f32 y, f32 z, f32 u, f32 v, u32 argb, u32 pcw)
{
    TaVertexPos pos;
    Vec2 uv;

    Menu_SetVertexPos(&pos, x, y, z);
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, argb, 0xff000000u, pcw);
}

/* Draws the sprite as a quad from (x0, y0) to (x1, y1), turned by angle about (x0, y0) (a 16-bit binary angle).
 * The polygon header takes the texture and the alpha setting, then four vertices are sent. */
void Menu_DrawSprite(OverlaySprite *sprite, SpriteTexture *texture, u32 argb, s32 angle, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth)
{
    PvrPolyHeader *header;
    f32 u_max;
    f32 v_max;
    f32 sin_angle;
    f32 cos_angle;
    f32 dx;
    f32 width_x;
    f32 width_y;
    f32 height_x;
    f32 height_y;
    u32 neg_angle;

    if (texture == NULL) {
        return;
    }

    header = &sprite->header;
    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = texture;
    if (texture->has_alpha == 0u) {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    }

    /* A flipped axis covers the texture twice. */
    u_max = 1.0f;
    if ((header->tsp & PVR_TSP_FLIP_U) != 0u) {
        u_max = 2.0f;
    }
    v_max = 1.0f;
    if ((header->tsp & PVR_TSP_FLIP_V) != 0u) {
        v_max = 2.0f;
    }

    PvrHeader_Submit(header);

    if (angle == 0) {
        Menu_WriteSpriteCorner(x0, y0, depth, 0.0f, 0.0f, argb, 0xe0000000u);
        Menu_WriteSpriteCorner(x1, y0, depth, u_max, 0.0f, argb, 0xe0000000u);
        Menu_WriteTexVertex(x0, y1, depth, 0.0f, v_max, argb, 0xff000000u);
        Menu_WriteTexVertexEnd(x1, y1, depth, u_max, v_max, argb, 0xff000000u);
        return;
    }

    /* The two edges from (x0, y0), rotated. */
    neg_angle = 0u - (u32)angle;
    sh4_fsca(neg_angle, &sin_angle, &cos_angle);
    dx = x1 - x0;
    width_x = cos_angle * dx;
    width_y = sin_angle * dx;
    height_x = (y0 - y1) * sin_angle;
    height_y = (y1 - y0) * cos_angle;

    Menu_WriteSpriteCorner(x0, y0, depth, 0.0f, 0.0f, argb, 0xe0000000u);
    Menu_WriteSpriteCorner(x0 + width_x, y0 + width_y, depth, u_max, 0.0f, argb, 0xe0000000u);
    Menu_WriteSpriteCorner(x0 + height_x, y0 + height_y, depth, 0.0f, v_max, argb, 0xe0000000u);
    Menu_WriteSpriteCorner((x0 + width_x) + height_x, (y0 + width_y) + height_y, depth, u_max, v_max, argb, 0xf0000000u);
}
