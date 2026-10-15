#include "game.h"

/* Sends one vertex of a glyph quad: a screen position at the glyph depth, with its texture coordinates. */
static void Glyph_WriteVertex(f32 px, f32 py, f32 depth, f32 u, f32 v, u32 color, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = px;
    vertex.pos.y = py;
    vertex.pos.z = depth;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&vertex, &uv, color, PVR_OFFSET_ARGB_NONE, pcw);
}

/* Draws the active font's glyph for code with its pen at (x, y): the glyph offset is removed, the quad snaps to
 * whole pixels, and it is sent as a strip using the glyph's texture. */
void Font_DrawGlyph(s32 code, f32 x, f32 y)
{
    TextFont *font;
    FontGlyph *glyph;
    SpriteTexture *texture;
    PvrPolyHeader *header;
    u32 color;
    f32 depth;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    font = g_activeFont;
    glyph = Font_GetGlyph(font, code);
    if (glyph == NULL || glyph->texture == NULL) {
        return;
    }
    texture = glyph->texture;

    left = floorf((x - glyph->offset_x) + 0.5f);
    top = floorf((y - glyph->offset_y) + 0.5f);
    right = left + glyph->width;
    bottom = top + glyph->height;

    if (texture != g_lastGlyphTexture || g_textDrawing == 0) {
        /* glyph header: bilinear filtering while its texture is submitted, point sampling afterwards */
        header = &g_pvrHeaders[FONT_GLYPH_HEADER];
        header->tsp = (header->tsp & ~PVR_TSP_FILTER_MASK) | PVR_TSP_FILTER_BILINEAR;
        header->texture = texture;
        PvrHeader_Submit(header);
        header->tsp &= ~PVR_TSP_FILTER_MASK;
        g_lastGlyphTexture = texture;
    }

    depth = g_spriteDepthAlpha;
    /* TextFont word 0x0c (the font's colour; TextFontEx is not declared) */
    color = *(u32 *)((u8 *)font + 0x0c);

    Glyph_WriteVertex(left, top, depth, glyph->uv.u0, glyph->uv.v0, color, PVR_PCW_VERTEX);
    Glyph_WriteVertex(right, top, depth, glyph->uv.u1, glyph->uv.v0, color, PVR_PCW_VERTEX);
    Glyph_WriteVertex(left, bottom, depth, glyph->uv.u0, glyph->uv.v1, color, PVR_PCW_VERTEX);
    Glyph_WriteVertex(right, bottom, depth, glyph->uv.u1, glyph->uv.v1, color, PVR_PCW_VERTEX_END);
}
