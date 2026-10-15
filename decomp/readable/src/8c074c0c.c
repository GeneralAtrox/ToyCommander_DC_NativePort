#include "game.h"

/* Writes one TA vertex of a sprite: position, texture coordinates, colour and parameter control word. */
static void write_sprite_vertex(f32 x, f32 y, f32 z, f32 u, f32 v, u32 argb, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    uv.x = u;
    uv.y = v;
    sh4_set_r(14, sh4_r(14));
    PvrVertex_WriteTex(&vertex, &uv, argb, PVR_OFFSET_ARGB_NONE, pcw);
}

static void submit_header(PvrPolyHeader *header)
{
    sh4_set_r(14, sh4_r(14));
    PvrHeader_Submit(header);
}

/* Draws a sprite with its pivot at pos: a textured quad (four TA vertices in strip order) when the sprite has a
 * texture, otherwise a flat rectangle through Draw_RectStrip. */
void Lib_SpriteDraw(LibSprite *sprite, const TaVertexPos *pos)
{
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 z;

    if (sprite == NULL) {
        return;
    }

    if (sprite->texture != NULL) {
        submit_header((PvrPolyHeader *)sprite->renderState);

        x0 = (pos->pos.x - sprite->pivotX) + 1.0f;
        y0 = (pos->pos.y - sprite->pivotY) + 1.0f;
        x1 = x0 + sprite->width;
        y1 = y0 + sprite->height;
        z = pos->pos.z;

        write_sprite_vertex(x0, y0, z, sprite->u0, sprite->v0, sprite->argb, PVR_PCW_VERTEX);
        write_sprite_vertex(x1, y0, z, sprite->u1, sprite->v0, sprite->argb, PVR_PCW_VERTEX);
        write_sprite_vertex(x0, y1, z, sprite->u0, sprite->v1, sprite->argb, PVR_PCW_VERTEX);
        write_sprite_vertex(x1, y1, z, sprite->u1, sprite->v1, sprite->argb, PVR_PCW_VERTEX_END);
    } else {
        submit_header(&g_pvrHeaders[4]);

        x0 = (pos->pos.x - sprite->pivotX) + 1.0f;
        y0 = (pos->pos.y - sprite->pivotY) + 1.0f;
        x1 = x0 + sprite->width;
        y1 = y0 + sprite->height;

        sh4_set_r(14, sh4_r(14));
        Draw_RectStrip(0x7fffffffu, x0, y0, x1, y1);
    }
}
