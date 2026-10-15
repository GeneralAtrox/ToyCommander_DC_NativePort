#include "game.h"

/* One corner of a glyph quad: a screen position and a texture coordinate, sent to the TA. */
static void Text_EmitCorner(f32 px, f32 py, f32 u, f32 v, u32 color, u32 pcw)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = px;
    pos.pos.y = py;
    pos.pos.z = g_spriteDepthAlpha;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, color, 0xff000000u, pcw);
}

/* Draws text with g_currentFont: one quad per visible character, left to right from (x, y), stopping at the clip
 * limit. x or y equal to TEXT_CENTER centres the text on that axis. */
void Text_Draw(const char *text, f32 x, f32 y)
{
    FontSheet *font;
    const char *cursor;
    u8 ch;
    Vec2 glyph;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 limit_x;
    f32 pen_x;
    f32 right;
    f32 top;
    f32 bottom;
    f32 half_screen;
    u32 color;

    if (x > g_clipMaxX) {
        return;
    }
    if (y > g_clipMaxY) {
        return;
    }
    if (g_textOutlineColor != TEXT_NO_OUTLINE) {
        Text_DrawOutlined(text, x, y);
        return;
    }
    if (text == NULL || *text == '\0') {
        return;
    }
    font = g_currentFont;
    if (font->texture == NULL) {
        return;
    }

    color = g_textColor;
    limit_x = g_clipMaxX;
    if (g_textExtendClip != 0) {
        limit_x = limit_x + g_defaultFont.glyph_w;
    }
    PvrHeader_Submit(&font->header);

    if (x == TEXT_CENTER) {
        half_screen = g_screenWidth * 0.5f;
        x = half_screen - Text_GetWidth(text) * 0.5f;
    }
    if (y == TEXT_CENTER) {
        y = g_screenHeight * 0.5f - g_defaultFont.glyph_h * 0.5f;
    }

    pen_x = floorf(x + 0.5f);
    top = floorf(y + 0.5f);
    bottom = top + font->glyph_h;

    cursor = text;
    for (;;) {
        right = pen_x + font->glyph_w;
        if (*cursor == '\0' || right > limit_x) {
            return;
        }
        ch = (u8)*cursor;
        cursor++;
        if (ch > TEXT_FIRST_GLYPH) {
            glyph = font->glyph_uv[ch - TEXT_FIRST_GLYPH];
            u0 = glyph.x;
            v0 = glyph.y;
            u1 = u0 + font->cell_u;
            v1 = v0 + font->cell_v;
            /* 0xe0000000 is a plain vertex; 0xf0000000 ends the strip */
            Text_EmitCorner(pen_x, top, u0, v0, color, 0xe0000000u);
            Text_EmitCorner(right, top, u1, v0, color, 0xe0000000u);
            Text_EmitCorner(pen_x, bottom, u0, v1, color, 0xe0000000u);
            Text_EmitCorner(right, bottom, u1, v1, color, 0xf0000000u);
        }
        pen_x = pen_x + font->glyph_w;
    }
}
