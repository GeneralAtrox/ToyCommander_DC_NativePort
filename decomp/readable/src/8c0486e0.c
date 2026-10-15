#include "game.h"

/* Sets the colour of the overlay font (or the builtin font when no overlay font is set). The global is read
 * on every call, because a draw call in between may change it. */
static void set_word_color(u32 color)
{
    TextFontEx *font = FONT_EX(g_overlayFont);

    if (font == NULL) {
        font = &g_defaultTextFont;
    }
    font->color = color;
}

/* Draws one word of the scroll box, then its shadow. Where the word crosses the top or bottom edge of the
 * clip rectangle, its alpha is the visible part of the word. */
static void scroll_draw_word(const TextWord *word, f32 text_y, f32 line_height)
{
    f32 word_top = word->y + text_y;
    f32 word_bottom = word_top + line_height;
    u32 alpha = 255u;

    if (word_bottom > g_textScrollClip.y1) {
        alpha = (u32)sh4_ftrc((g_textScrollClip.y1 - word->y - text_y) * 255.0f / line_height);
    }
    if (g_textScrollClip.y0 > word_top) {
        alpha = (u32)sh4_ftrc((word_bottom - g_textScrollClip.y0) * 255.0f / line_height);
    }
    if (alpha == 0u) {
        alpha = 1u;
    }
    alpha <<= 24;

    set_word_color(alpha + word->color);
    Font_DrawText(word->text, word->x, word->y + text_y, 0.98999995f);

    set_word_color(alpha + TEXTBOX_COLOR_SHADOW);
    Font_DrawText(word->text, word->x - 3.0f, word->y + text_y + 3.0f, 0.98899996f);
}

/* Draws the words of the scroll text box that overlap its clip rectangle. The scroll offset is clamped to the
 * text height and written back to *scroll; the text is moved up by it. */
void TextScroll_Draw(f32 *scroll)
{
    f32 offset;
    f32 clip_height;
    f32 line_height;
    f32 text_y;
    s32 i;

    offset = *scroll;
    if (0.0f > offset) {
        offset = 0.0f;
    }

    clip_height = g_textScrollClip.y1 - g_textScrollClip.y0;
    if (g_textScrollHeight > clip_height) {
        f32 max_offset = g_textScrollHeight - clip_height;

        if (offset > max_offset) {
            offset = max_offset;
        }
    } else {
        offset = 0.0f;
    }
    *scroll = offset;

    text_y = g_textScrollClip.y0 - offset;
    line_height = g_textBoxScale * 38.0f;
    Font_Select(g_overlayFont, g_textBoxScale, 0.0f, 0.0f);

    for (i = 0; i < g_textScrollWordCount; i++) {
        TextWord *word = &g_textWords[i];
        f32 word_top = word->y + text_y;
        f32 word_bottom = word_top + line_height;

        /* Words are laid out top to bottom: the first one below the clip ends the list. */
        if (!(g_textScrollClip.y1 > word_top)) {
            return;
        }
        if (word_bottom > g_textScrollClip.y0) {
            scroll_draw_word(word, text_y, line_height);
        }
    }
}
