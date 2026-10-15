#include "game.h"

/* Emits one strip vertex. The callee reads the texture coordinate from the block's first two words and the
   position from the three words after the zero word, so the block has that layout. */
static void Sprite_EmitVertex(f32 u, f32 v, f32 x, f32 y, f32 z, u32 control)
{
    struct {
        Vec2 uv;
        u32 zero;
        Vec3 pos;
    } vertex;

    vertex.uv.x = u;
    vertex.uv.y = v;
    vertex.zero = 0u;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteTex((const TaVertexPos *)(uintptr_t)((s32)(uintptr_t)&vertex.zero), (const Vec2 *)&vertex.uv, 0xffffffffu, 0xff000000u, control);
}

/* Draws a textured rectangle: marks the header textured, submits it, then emits the four corners as one strip.
   Flipped axes double the texture coordinate range. */
void Sprite_DrawRect(PvrPolyHeader *h, SpriteTexture *tex, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth)
{
    f32 u_max;
    f32 v_max;

    h->pcw |= PVR_PCW_TEXTURE;
    h->texture = tex;
    if (tex != NULL && tex->has_alpha != 0u) {
        h->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        h->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    }
    u_max = (h->tsp & PVR_TSP_FLIP_U) ? 2.0f : 1.0f;
    v_max = (h->tsp & PVR_TSP_FLIP_V) ? 2.0f : 1.0f;

    PvrHeader_Submit(h);

    Sprite_EmitVertex(0.0f, 0.0f, x0, y0, depth, 0xe0000000u);
    Sprite_EmitVertex(u_max, 0.0f, x1, y0, depth, 0xe0000000u);
    Sprite_EmitVertex(0.0f, v_max, x0, y1, depth, 0xe0000000u);
    Sprite_EmitVertex(u_max, v_max, x1, y1, depth, 0xf0000000u);
}
