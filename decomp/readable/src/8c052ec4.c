#include "game.h"

/* Mean of four coordinates, summed left to right, then scaled by 0.25. */
static f32 CornerMean(f32 a, f32 b, f32 c, f32 d)
{
    return (((a + b) + c) + d) * 0.25f;
}

/* Largest of four coordinates, comparing in order and keeping the earlier value on ties. */
static f32 CornerMax(f32 a, f32 b, f32 c, f32 d)
{
    f32 largest = a;

    largest = (largest > b) ? largest : b;
    largest = (largest > c) ? largest : c;
    largest = (largest > d) ? largest : d;
    return largest;
}

/* Lays a string out as a rotated quad. corners[0] is the origin, corners[1] the pen after the text, and
 * corners[2] and corners[3] are the same points moved by the font height across the baseline. Then the quad is
 * moved by the align flags. An x or y of -32768 centres it on the screen instead. */
void Font_GetTextQuad(TextQuad *out, s32 angle, u32 align, const char *text, f32 x, f32 y)
{
    TextFont *font = g_activeFont;
    f32 sin_angle;
    f32 cos_angle;
    f32 line_height;
    f32 spacing;
    f32 space_width;
    f32 down_x;
    f32 down_y;
    f32 space_x;
    f32 space_y;
    f32 spacing_x;
    f32 spacing_y;
    f32 pen_x;
    f32 pen_y;
    f32 dx;
    f32 dy;
    s32 i;

    if ((s32)font->glyph_count <= 0 && font->encoding == FONT_ENCODING_NONE) {
        return;
    }
    if (text == NULL || *text == '\0') {
        return;
    }

    sh4_fsca(0u - (u32)angle, &sin_angle, &cos_angle);

    /* TextFont fields past 0x08 are not declared yet: line height, spacing after each glyph, space advance. */
    line_height = *(f32 *)((u8 *)font + 0x14);
    spacing = *(f32 *)((u8 *)font + 0x20);
    space_width = *(f32 *)((u8 *)font + 0x24);

    down_x = -(line_height * sin_angle);
    down_y = line_height * cos_angle;
    space_x = cos_angle * space_width;
    space_y = sin_angle * space_width;
    spacing_x = cos_angle * spacing;
    spacing_y = sin_angle * spacing;

    pen_x = 0.0f;
    pen_y = 0.0f;
    out->corners[0].x = pen_x;
    out->corners[0].y = pen_y;
    out->corners[3].x = pen_x + down_x;
    out->corners[3].y = pen_y + down_y;

    while (*text != '\0') {
        s32 code = 0;
        f32 glyph_width = 0.0f;
        f32 step_x;
        f32 step_y;

        text = Font_NextChar(text, &code);
        if (code > FONT_SPACE_CODE) {
            Font_GetGlyphSize(NULL, code, &glyph_width, NULL);
            step_x = cos_angle * glyph_width;
            step_y = sin_angle * glyph_width;
        } else {
            step_x = space_x;
            step_y = space_y;
        }
        pen_x = pen_x + step_x;
        pen_y = pen_y + step_y;
        pen_x = pen_x + spacing_x;
        pen_y = pen_y + spacing_y;
    }

    out->corners[1].x = pen_x;
    out->corners[1].y = pen_y;
    out->corners[2].x = pen_x + down_x;
    out->corners[2].y = pen_y + down_y;

    if (x == -32768.0f) {
        dx = (g_screenWidth * 0.5f) - CornerMean(out->corners[0].x, out->corners[1].x,
                                                 out->corners[2].x, out->corners[3].x);
    } else if ((align & TEXT_ALIGN_CENTER_X) != 0u) {
        dx = x - CornerMean(out->corners[0].x, out->corners[1].x,
                            out->corners[2].x, out->corners[3].x);
    } else if ((align & TEXT_ALIGN_RIGHT) != 0u) {
        dx = x - CornerMax(out->corners[0].x, out->corners[1].x,
                           out->corners[2].x, out->corners[3].x);
    } else {
        dx = x;
    }

    if (y == -32768.0f) {
        dy = (g_screenHeight * 0.5f) - CornerMean(out->corners[0].y, out->corners[1].y,
                                                  out->corners[2].y, out->corners[3].y);
    } else if ((align & TEXT_ALIGN_CENTER_Y) != 0u) {
        dy = y - CornerMean(out->corners[0].y, out->corners[1].y,
                            out->corners[2].y, out->corners[3].y);
    } else if ((align & TEXT_ALIGN_BOTTOM) != 0u) {
        dy = y - CornerMax(out->corners[0].y, out->corners[1].y,
                           out->corners[2].y, out->corners[3].y);
    } else {
        dy = y;
    }

    for (i = 0; i < 4; i++) {
        out->corners[i].x = out->corners[i].x + dx;
        out->corners[i].y = out->corners[i].y + dy;
    }
}
