#include "game.h"

/* u32 to f32 the way the original converts it: as a signed value, then 2^32 is added when the top bit is set. */
static f32 Debug_U32ToF32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Shows a word-wrapped message in a box in the middle of the screen, one line per token, until a button is
 * pressed after it was released once (no_exit != 0 skips the button check). Returns 0 if the text could not
 * be split, otherwise 1 once dismissed. */
s32 Debug_Alert(u32 unused_stream, const char *message, u32 unused_r6, s32 no_exit)
{
    s32 frame_was_open;
    s32 saved_mouse_cursor_on;
    s32 max_chars;
    LibTokenList *list;
    char **lines;
    u32 line_count;
    u32 widest_chars;
    f32 line_gap;
    f32 text_height;
    f32 box_width;
    f32 box_height;
    f32 box_left;
    f32 box_top;
    f32 box_right;
    f32 box_bottom;
    f32 strip_bottom;
    f32 first_line_y;
    f32 line_y;
    f32 half_width;
    f32 text_x;
    s32 button_armed;
    u32 i;

    (void)unused_stream;
    (void)unused_r6;

    frame_was_open = g_frameIsOpenFn();
    saved_mouse_cursor_on = g_mouseCursorOn;

    max_chars = sh4_ftrc((f32)sh4_ftrc(g_screenWidth - 20.0f) / g_defaultFont.glyph_w);
    list = Lib_TokenListCreate(message, g_strLineBreaks, max_chars);
    if (list == NULL) {
        return 0;
    }

    lines = list->tokens;
    line_count = list->count;
    widest_chars = list->max_len;

    box_width = g_defaultFont.glyph_w * Debug_U32ToF32(widest_chars);
    box_width = box_width + 20.0f;

    line_gap = Debug_U32ToF32(line_count - 1) * 5.0f;
    text_height = g_defaultFont.glyph_h * Debug_U32ToF32(line_count);
    text_height = text_height + line_gap;
    box_height = text_height + 20.0f;

    box_left = g_screenWidth * 0.5f - box_width * 0.5f;
    box_right = box_left + box_width;
    box_top = g_screenHeight * 0.5f - box_height * 0.5f;
    box_bottom = box_height + box_top;
    strip_bottom = box_bottom - 1.0f;
    first_line_y = box_top + 10.0f;

    if (frame_was_open != 0) {
        g_frameEndFn();
    }
    g_mouseCursorOn = 1;
    button_armed = 0;

    for (;;) {
        App_Idle();
        if (no_exit == 0) {
            if (Lib_InputAnyButtonPressed(0xffffffffu) == 0) {
                button_armed = 1;
            } else if (button_armed != 0) {
                break;
            }
        }
        if (g_frameBeginFn() == 0) {
            continue;
        }

        PvrHeader_Submit(&g_pvrHeaders[4]);
        Lib_DrawRectFrame(0xffffffffu, box_left, box_top, box_right, box_bottom, g_spriteDepthNoAlpha);
        PvrHeader_Submit(&g_pvrHeaders[12]);
        Draw_RectStrip(0x7f0000c0u, box_left + 1.0f, box_top + 1.0f, box_right - 1.0f, strip_bottom);

        g_textColor = 0xffffffffu;
        g_textOutlineColor = TEXT_NO_OUTLINE;
        line_y = first_line_y;
        for (i = 0; i < line_count; i++) {
            half_width = Text_GetWidth(lines[i]) * 0.5f;
            text_x = g_screenWidth * 0.5f - half_width;
            Text_Draw(lines[i], text_x, line_y);
            line_y = line_y + 10.0f;
        }

        g_frameEndFn();
    }

    g_mouseCursorOn = saved_mouse_cursor_on;
    if (frame_was_open != 0) {
        g_frameBeginFn();
    }
    Lib_TokenListFree(list);
    return 1;
}
