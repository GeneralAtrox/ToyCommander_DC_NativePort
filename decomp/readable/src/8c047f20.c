#include "game.h"

/* Spreads the words from line_start to count over the box width x1, so the line ends at x1 (when justified). */
static void TextBox_JustifyLine(s32 line_start, s32 count, f32 x1)
{
    TextWord *words = g_textWords;
    f32 words_width = 0.0f;
    f32 gap = 0.0f;
    s32 gaps = count - line_start - 1;
    s32 i;

    for (i = line_start; i < count; i++) {
        words_width = words_width + words[i].width;
    }
    if (gaps != 0) {
        gap = ((x1 - words[line_start].x) - words_width) / (f32)gaps;
    }
    for (i = line_start; i + 1 < count; i++) {
        words[i + 1].x = words[i].x + words[i].width + gap;
    }
}

/* Copies the word at cursor into word (at most TEXT_WORD_MAX chars). The spaces after a word are NUL-terminated
 * in g_textBuffer and skipped; a word cut at the limit is not followed by a skip. Returns the cursor after it. */
static char *TextBox_ReadWord(char *cursor, char *word, u32 *word_len)
{
    u32 len = 0;

    while ((u8)*cursor > 0x20u && len < TEXT_WORD_MAX) {
        word[len] = *cursor;
        len++;
        cursor++;
    }
    if (len < TEXT_WORD_MAX) {
        while ((u8)*cursor <= 0x20u && *cursor != 0) {
            *cursor = 0;
            cursor++;
        }
    }
    word[len] = 0;
    *word_len = len;
    return cursor;
}

/* One layout pass at scale. Returns 0 when a word fits neither on the line nor on a new one; the caller then
 * shrinks the scale and starts again. Otherwise returns 1 with the number of words in *word_count. */
static int TextBox_LayoutPass(const char *text, u32 length, f32 x0, f32 y0, f32 x1, f32 y1, f32 indent_x,
                              f32 scale, s32 *word_count)
{
    TextWord *words = g_textWords;
    char *cursor = g_textBuffer;
    char word[TEXT_WORD_MAX + 1];
    f32 line_height = scale * 38.0f;
    f32 paragraph_height = scale * 76.0f;
    f32 pen_x = x0;
    f32 pen_y = y0;
    f32 width;
    u32 word_len;
    u8 first;
    u32 color = TEXTBOX_COLOR_DEFAULT;
    s32 line_start = 0;
    s32 count = 0;

    Font_Select(g_overlayFont, scale, 0.0f, 0.0f);
    Mem_Copy(g_textBuffer, text, length);
    g_textBuffer[length] = 0;
    words[0].x = x0;

    while (*cursor != 0) {
        words[count].text = cursor;
        cursor = TextBox_ReadWord(cursor, word, &word_len);
        if (word_len == 0) {
            continue;
        }

        first = (u8)word[0];
        if (first == 0xa7 || first == 0xb5 || first == 0x40 || first == 0xa4) {
            /* Marker words: set justification and colour; a one-char marker also moves the pen. */
            g_textJustify = 1;
            color = TEXTBOX_COLOR_DEFAULT;
            if (first == 0xb5) {
                color = TEXTBOX_COLOR_WHITE;
            } else if (first == 0x40) {
                color = TEXTBOX_COLOR_HIGHLIGHT;
            }
            if (word_len != 1) {
                continue;
            }
            line_start = count;
            if (first == 0xa4) {
                g_textJustify = 0;
                pen_x = indent_x;
                pen_y = pen_y + line_height;
            } else {
                pen_x = x0;
                if (count != 0) {
                    pen_y = pen_y + paragraph_height;
                }
            }
            continue;
        }

        width = Font_GetTextWidth(word);
        if (pen_x + width > x1) {
            if (pen_y + paragraph_height > y1) {
                return 0;
            }
            if (width > x1 - words[line_start].x) {
                return 0;
            }
            if (g_textJustify != 0) {
                TextBox_JustifyLine(line_start, count, x1);
            }
            line_start = count;
            pen_x = x0;
            pen_y = pen_y + line_height;
        }

        words[count].x = pen_x;
        words[count].y = pen_y;
        words[count].width = width;
        words[count].color = color;
        count = count + 1;
        pen_x = pen_x + width;
        pen_x = sh4_fmac(10.0f, scale, pen_x);
    }

    *word_count = count;
    return 1;
}

/* Lays the text out in the box (x0, y0)-(x1, y1) at scale, shrinking the scale until every word fits. */
void TextBox_Layout(const char *text, f32 x0, f32 y0, f32 x1, f32 y1, f32 scale)
{
    u32 length;
    f32 indent_x;
    s32 word_count = 0;

    g_textBoxWordCount = 0;
    g_textJustify = 1;
    if (text == 0) {
        return;
    }

    length = strlen(text);
    if ((s32)length >= TEXT_BUFFER_MAX) {
        length = TEXT_BUFFER_MAX;
    }
    indent_x = sh4_fmac(0.099999994f, x1 - x0, x0);

    while (!TextBox_LayoutPass(text, length, x0, y0, x1, y1, indent_x, scale, &word_count)) {
        scale = scale - 0.049999997f * scale;
    }
    g_textBoxWordCount = word_count;
    g_textBoxScale = scale;
}
