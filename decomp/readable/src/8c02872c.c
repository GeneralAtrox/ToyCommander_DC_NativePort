#include "game.h"

/* Draws the text twice: first a shadow offset by (-2 * scale, +2 * scale) in shadow_color, then the text itself
 * in color. With fit_to_screen, the scale is reduced so the text's horizontal extent fits the screen margins. */
void Menu_DrawShadowText(const char *text, s32 angle, u32 align, u32 color, u32 shadow_color, s32 fit_to_screen, f32 scale, f32 x, f32 y, f32 depth)
{
    TextFontEx *font;
    TextQuad quad;
    f32 shadow_offset;
    f32 text_scale;
    f32 min_x;
    f32 max_x;
    f32 left_margin;
    f32 right_margin;
    s32 index;
    f32 corner_x;
    f32 span;
    f32 left_over;
    f32 right_over;
    f32 overhang;

    shadow_offset = scale * 2.0f;
    text_scale = scale;
    Font_Select(g_overlayFont, scale, 0.0f, 0.0f);

    if (fit_to_screen != 0) {
        min_x = 8000.0f;
        max_x = 0.0f;
        Font_GetTextQuad(&quad, angle, align, text, x, y);
        for (index = 0; index < 4; index++) {
            corner_x = quad.corners[index].x;
            if (min_x > corner_x) {
                min_x = corner_x;
            } else if (corner_x > max_x) {
                max_x = corner_x;
            }
        }

        left_margin = (f32)g_screenMarginsEdit[0];
        right_margin = (f32)g_screenMarginsEdit[2];
        if (left_margin > min_x || max_x > g_screenWidth - right_margin - 1.0f) {
            span = max_x - min_x;
            left_over = left_margin - min_x;
            right_over = max_x - g_screenWidth + right_margin + 1.0f;
            overhang = 0.0f;
            if (left_over > 0.0f) {
                overhang = left_over;
            }
            if (right_over > 0.0f) {
                overhang = overhang + right_over;
            }
            text_scale = text_scale * ((span - overhang) / span);
        }
    }

    Font_Select(g_overlayFont, text_scale, 0.0f, 0.0f);

    font = g_overlayFont ? FONT_EX(g_overlayFont) : &g_defaultTextFont;
    font->color = shadow_color;
    Font_DrawTextRotated(angle, align, text, x - shadow_offset, y + shadow_offset, depth - 0.01f);

    font = g_overlayFont ? FONT_EX(g_overlayFont) : &g_defaultTextFont;
    font->color = color;
    Font_DrawTextRotated(angle, align, text, x, y, depth);
}
