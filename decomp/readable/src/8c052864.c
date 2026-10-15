#include "game.h"

/* Writes one glyph corner: position (px, py) at the sprite depth, uv (u, v) from the glyph. The base colour is
 * the font's colour word (TextFontEx +0x0c, read as a plain word). */
static void write_glyph_vertex(const TextFont *font, f32 px, f32 py, f32 u, f32 v, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;
    u32 base_argb;

    vertex.zero = 0.0f;
    vertex.pos.x = px;
    vertex.pos.y = py;
    vertex.pos.z = g_spriteDepthAlpha;
    uv.x = u;
    uv.y = v;
    base_argb = *(const u32 *)((const u8 *)font + 0x0c);
    PvrVertex_WriteTex(&vertex, &uv, base_argb, PVR_OFFSET_ARGB_NONE, pcw);
}

/* Draws the glyph for code from the active font as a quad whose top left corner is (x, y). dir is the
 * unit direction of the glyph's x axis; its y axis is dir turned a quarter turn. */
void Font_DrawGlyphRotated(s32 code, const Vec2 *dir, f32 x, f32 y)
{
    TextFont *font;
    FontGlyph *glyph;
    PvrPolyHeader *header;
    f32 right_x;
    f32 right_y;
    f32 down_x;
    f32 down_y;

    font = g_activeFont;
    glyph = Font_GetGlyph(font, code);
    if (glyph == NULL || glyph->texture == NULL) {
        return;
    }

    right_x = dir->x * glyph->width;
    right_y = dir->y * glyph->width;
    down_x = -(glyph->height * dir->y);
    down_y = glyph->height * dir->x;

    header = &g_pvrHeaders[FONT_GLYPH_HEADER];
    if (glyph->texture != g_lastGlyphTexture || g_textDrawing == 0) {
        header->tsp = (header->tsp & ~PVR_TSP_FILTER_MASK) | FONT_TSP_BILINEAR;
        header->texture = glyph->texture;
        PvrHeader_Submit(header);
        header->tsp &= ~PVR_TSP_FILTER_MASK;
        g_lastGlyphTexture = glyph->texture;
    }

    write_glyph_vertex(font, x, y, glyph->uv.u0, glyph->uv.v0, PVR_PCW_VERTEX);
    write_glyph_vertex(font, x + right_x, y + right_y, glyph->uv.u1, glyph->uv.v0, PVR_PCW_VERTEX);
    write_glyph_vertex(font, x + down_x, y + down_y, glyph->uv.u0, glyph->uv.v1, PVR_PCW_VERTEX);
    write_glyph_vertex(font, x + right_x + down_x, y + right_y + down_y, glyph->uv.u1, glyph->uv.v1,
                       PVR_PCW_VERTEX_END);
}
