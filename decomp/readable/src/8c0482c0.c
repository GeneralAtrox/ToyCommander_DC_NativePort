#include "game.h"

/* Copies the next word at *cursor into token (at most TEXT_WORD_MAX chars, NUL-terminated) and moves the cursor
 * past it. The separators after the word are NUL-terminated in g_textBuffer, so each word text is a string. */
static s32 read_token(char **cursor, char *token)
{
    char *p = *cursor;
    s32 length = 0;

    while ((u8)*p > 32) {
        token[length] = *p;
        length++;
        p++;
        if (length >= TEXT_WORD_MAX) {
            token[length] = '\0';
            *cursor = p;
            return length;
        }
    }
    while (*p != '\0' && (u8)*p <= 32) {
        *p = '\0';
        p++;
    }
    token[length] = '\0';
    *cursor = p;
    return length;
}

/* Spreads the words line_start..word_count-1 so that the line runs from its first word to x1. */
static void justify_line(s32 line_start, s32 word_count, f32 x1)
{
    TextWord *words = g_textWords;
    f32 total = 0.0f;
    f32 gap = 0.0f;
    s32 i;

    for (i = line_start; i < word_count; i++) {
        total = total + words[i].width;
    }
    if (word_count - line_start - 1 != 0) {
        gap = ((x1 - words[line_start].x) - total) / (f32)(word_count - line_start - 1);
    }
    for (i = line_start + 1; i < word_count; i++) {
        words[i].x = words[i - 1].x + words[i - 1].width + gap;
    }
}

/* Splits text into words and lays them out in g_textWords inside the rectangle x0, y0 .. x1, y1, wrapping
 * lines. If a word is too wide for a line, the scale is reduced and the layout starts again. Markers (the
 * first char of a word) set the colour or the line; a page mark ends the text when stop_at_page_mark is 1. */
void TextScroll_Layout(const char *text, s32 stop_at_page_mark, f32 x0, f32 y0, f32 x1, f32 y1, f32 scale)
{
    char *buffer = g_textBuffer;
    TextWord *words = g_textWords;
    char token[TEXT_WORD_MAX + 1];
    char *p;
    s32 text_len;
    s32 word_count = 0;
    s32 line_start = 0;
    s32 token_len;
    s32 fits;
    f32 indent_x;
    f32 pen_x = 0.0f;
    f32 pen_y = 0.0f;
    f32 line_height = 0.0f;
    f32 width;
    u32 color = TEXTBOX_COLOR_DEFAULT;
    u8 first;

    g_textScrollWordCount = 0;
    g_textScrollHeight = 0.0f;
    if (text == NULL) {
        return;
    }
    g_textScrollClip.x0 = x0;
    g_textScrollClip.y0 = y0;
    g_textScrollClip.x1 = x1;
    g_textScrollClip.y1 = y1;

    text_len = (s32)strlen(text);
    if (text_len >= TEXT_BUFFER_MAX) {
        text_len = TEXT_BUFFER_MAX;
    }
    indent_x = sh4_fmac(0.099999994f, x1 - x0, x0);

    do {
        fits = 1;
        color = TEXTBOX_COLOR_DEFAULT;
        Font_Select(g_overlayFont, scale, 0.0f, 0.0f);
        pen_x = x0;
        pen_y = 0.0f;
        Mem_Copy(buffer, text, (u32)text_len);
        p = buffer;
        buffer[text_len] = '\0';
        word_count = 0;
        line_start = 0;
        words[0].x = x0;
        line_height = 38.0f * scale;

        while (*p != '\0') {
            words[word_count].text = p;
            token_len = read_token(&p, token);
            if (token_len == 0) {
                continue;
            }

            first = (u8)token[0];
            if (first == 167 || first == 181 || first == 64 || first == 164) {
                /* A marker: 181 white, 64 highlight, the rest default colour. 164 starts an indented line
                 * that is not justified; 167 is a page mark. */
                g_textJustify = 1;
                color = TEXTBOX_COLOR_DEFAULT;
                if (first == 181) {
                    color = TEXTBOX_COLOR_WHITE;
                } else if (first == 64) {
                    color = TEXTBOX_COLOR_HIGHLIGHT;
                }
                if (token_len > 1) {
                    continue;
                }
                if (first == 167 && stop_at_page_mark == 1) {
                    break;
                }
                line_start = word_count;
                if (first != 164) {
                    pen_x = x0;
                    if (word_count != 0) {
                        pen_y = sh4_fmac(76.0f, scale, pen_y);
                    }
                    continue;
                }
                pen_x = indent_x;
                pen_y = pen_y + line_height;
                g_textJustify = 0;
                continue;
            }

            width = Font_GetTextWidth(token);
            if (pen_x + width > x1) {
                if (width > x1 - words[line_start].x) {
                    /* Too wide even for a fresh line: shrink the scale by 5% and lay out again. */
                    scale = scale - scale * 0.049999997f;
                    fits = 0;
                    break;
                }
                if (g_textJustify != 0) {
                    justify_line(line_start, word_count, x1);
                }
                line_start = word_count;
                pen_x = x0;
                pen_y = pen_y + line_height;
            }

            words[word_count].x = pen_x;
            words[word_count].y = pen_y;
            words[word_count].width = width;
            words[word_count].color = color;
            word_count++;
            pen_x = pen_x + width;
            pen_x = sh4_fmac(10.0f, scale, pen_x);
        }
    } while (!fits);

    g_textScrollWordCount = word_count;
    g_textBoxScale = scale;
    g_textScrollHeight = sh4_fmac(38.0f, scale, pen_y);
}
