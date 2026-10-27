#include "game.h"

/* Shows a message box with the text split at line delimiters: one button per token, the
 * box centred on screen. The frame hooks run around the box while it is open. */
void Lib_MsgBoxShow(const char *text)
{
    LibWindow window;
    LibTokenList *tokens;
    u32 savedR14;
    s32 hookOpen;
    f32 glyphW;
    f32 cellW;
    f32 fitW;
    f32 maxLen;
    s32 maxTokens;
    s32 cols;
    s32 rows;
    u32 count;
    u32 i;
    u32 lastRow;

    savedR14 = sh4_r(14);

    hookOpen = ((s32 (*)(const char *, u32, u32, u32))g_frameIsOpenFn)(text, 0u, 0u, 0u);

    glyphW = g_defaultFont.glyph_w;
    cellW = glyphW * 2.0f;
    fitW = g_screenWidth / cellW;
    fitW = fitW + (-2.0f);
    fitW = fitW * glyphW;
    fitW = sh4_fmac(2.0f, fitW, -6.0f);
    fitW = fitW / glyphW;
    maxTokens = (s32)sh4_ftrc(fitW);

    tokens = Lib_TokenListCreate(text, g_strMsgBoxDelims, maxTokens);
    if (tokens != NULL) {
        /* max_len is unsigned: add 2^32 back when the top bit is set */
        maxLen = (f32)(s32)tokens->max_len;
        if ((s32)tokens->max_len < 0) {
            maxLen = maxLen + 4294967296.0f;
        }

        cols = (s32)sh4_ftrc(sh4_fmac(glyphW, maxLen, 6.0f) / cellW) + 2;

        count = (u32)tokens->count;
        if (count > 1u) {
            rows = (s32)count + 2;
        } else {
            rows = 2;
        }

        Lib_WindowCreate(&window, cols, rows, 0u, g_strMsgBoxTitle, 0xff7b7bdbu, 0xffcfcf27u);

        lastRow = 0u;
        if (count > 1u) {
            for (i = 0u; i < (u32)tokens->count; i++) {
                Lib_WindowAddButton(&window, 0, 0, (s32)i + 1, cols, 1, 0x20000040u,
                                    tokens->tokens[i], 0xff7b7bdbu, 0xffffff57u);
                lastRow = i + 1u;
            }
        } else {
            Lib_WindowAddButton(&window, 1, 0, 0, cols, 2, 0x200000c0u,
                                tokens->tokens[0], 0xff7b7bdbu, 0xffffff57u);
        }

        Lib_WindowMoveTo(&window, LIB_WINDOW_POS_CENTER, LIB_WINDOW_POS_CENTER);
        window.event_fn = (LibWindowEventFn)Lib_MsgBoxOnEvent;

        if (hookOpen != 0) {
            ((s32 (*)(LibWindowEventFn, LibWindow *, u32, u32))g_frameEndFn)(
                (LibWindowEventFn)Lib_MsgBoxOnEvent, &window, 0u, lastRow);
        }

        sh4_set_r(14, savedR14);
        Lib_MsgBoxRun(&window);
        Lib_WindowDestroy(&window);

        if (hookOpen != 0) {
            ((s32 (*)(LibWindow *, LibWindow *, u32, u32))g_frameBeginFn)(
                &window, &window, 0u, lastRow);
        }

        Lib_TokenListFree(tokens);
    }
}
