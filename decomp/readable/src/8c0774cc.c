#include "game.h"

/* SH4 has no unsigned int to float conversion: convert as signed, then add 2^32 back when the top bit is set. */
static f32 u32_to_f32(u32 value)
{
    f32 result = (f32)(s32)value;
    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Shows a message box with the choices given as NULL-terminated string arguments (at most 10) and returns the
 * chosen 1-based number. Choices are laid out in a window; a value out of range gives the last choice. */
s32 Lib_MsgBoxAsk(const char *text, ...)
{
    va_list ap;
    LibWindow window;
    const char *choices[10];
    LibTokenList *list;
    s32 option_count = 0;
    s32 frame_open;
    s32 max_tokens;
    s32 cols;
    s32 rows;
    s32 token_count;
    s32 slot_cols;
    s32 last_cols;
    s32 i;
    u32 color;
    s32 item_cols;
    s32 last_row;
    s32 chosen;
    f32 glyph_w;
    f32 cell_w;
    f32 fit;
    f32 text_w;
    f32 cols_f;
    f32 max_len_f;

    frame_open = g_frameIsOpenFn();

    glyph_w = g_defaultFont.glyph_w;
    cell_w = glyph_w * 2.0f;
    fit = g_screenWidth / cell_w;
    fit = fit + (-2.0f);
    fit = fit * glyph_w;
    fit = 2.0f * fit;
    fit = (-6.0f) + fit;
    fit = fit / glyph_w;
    max_tokens = sh4_ftrc(fit);

    list = Lib_TokenListCreate(text, g_strMsgBoxDelims, max_tokens);
    if (list == NULL) {
        return 0;
    }

    va_start(ap, text);
    while (option_count < 10) {
        u32 word = va_arg(ap, u32);
        if (word == 0u) {
            break;
        }
        choices[option_count] = (const char *)(uintptr_t)word;
        option_count = option_count + 1;
    }
    va_end(ap);

    max_len_f = u32_to_f32(list->max_len);
    text_w = glyph_w * max_len_f;
    cols_f = text_w + 6.0f;
    cols_f = cols_f / (glyph_w * 2.0f);
    cols = sh4_ftrc(cols_f) + 2;

    token_count = list->count;
    rows = token_count + ((token_count > 1) ? 1 : 0) + 2;

    (void)Lib_WindowCreate(&window, cols, rows, 0u, g_strMsgBoxTitle, 0xff7b7bdbu, 0xffcfcf27u);

    if (token_count > 1) {
        for (i = 0; i < token_count; i++) {
            Lib_WindowAddButton(&window, option_count + i + 1, 0, i + 1, cols, 1, 0x20000040u,
                                list->tokens[i], 0xff7b7bdbu, 0xffffff57u);
        }
    } else {
        Lib_WindowAddButton(&window, 1, 0, 0, cols, 2, 0x20000040u, list->tokens[0], 0xff7b7bdbu, 0xffffff57u);
    }

    slot_cols = (s32)Shc_DivU32((u32)option_count, (u32)cols);
    last_cols = (s32)((u32)cols - (u32)slot_cols * (u32)(option_count - 1));

    for (i = 0; i < option_count; i++) {
        last_row = *(s32 *)((u8 *)&window + 0x28) - 1;
        color = 0xff7b7bdbu;
        item_cols = slot_cols;
        if (i == option_count - 1) {
            item_cols = last_cols;
        } else if (i == 0) {
            color = 0xffc70000u;
        }
        Lib_WindowAddTextItem(&window, i + 1, slot_cols * i, last_row, item_cols, 1, 0xa0000040u,
                              choices[i], color, 0xffffff57u);
    }

    Lib_WindowMoveTo(&window, LIB_WINDOW_POS_CENTER, LIB_WINDOW_POS_CENTER);

    *(u32 *)((u8 *)&window + 0x7c) = (u32)(uintptr_t)Lib_MsgBoxAskOnEvent;

    Lib_WindowSetFocus(&window, 1);
    Lib_WindowItemSetValue(&window, 1, option_count);

    if (frame_open != 0) {
        ((void (*)(LibWindow *, s32, s32))g_frameEndFn)(&window, 1, option_count);
    }

    Lib_MsgBoxRun(&window);

    chosen = Lib_WindowItemGetValue(&window, 1);
    if (chosen < 1 || chosen > option_count) {
        chosen = option_count;
    }

    Lib_WindowDestroy(&window);

    if (frame_open != 0) {
        (void)g_frameBeginFn();
    }

    Lib_TokenListFree(list);

    return chosen;
}
