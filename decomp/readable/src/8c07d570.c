#include "game.h"

/* Copies the window's rectangle, columns and rows into a saved-rectangle block, to restore later. */
static void Lib_WindowStoreMaximizeRect(LibWindow *window, void *saved)
{
    f32 *rect = (f32 *)saved;

    rect[0] = window->rect[0];
    rect[1] = window->rect[1];
    rect[2] = window->rect[2];
    rect[3] = window->rect[3];
    *(s32 *)((u8 *)saved + 0x10) = window->cols;
    *(s32 *)((u8 *)saved + 0x14) = window->rows;
}

/* Turns the window's maximize button into the maximize item, saves the window's rectangle and resizes it to
 * its maximum size, centred. Returns 0 when the window has no maximize button or may not be maximized. */
u32 Lib_WindowMaximize(LibWindow *window)
{
    LibWinItem *maxButton;
    void *saved;
    u32 style;

    if (window == NULL) {
        return 0;
    }
    maxButton = Lib_WindowFindItem(window, LIB_WINDOW_ID_6);
    if (maxButton == NULL) {
        return 0;
    }
    if ((window->style & 0x200u) == 0u) {
        return 0;
    }

    saved = Mem_AllocAligned(0x18u);
    if (saved != NULL) {
        Lib_WindowStoreMaximizeRect(window, saved);
        maxButton->target = saved;
    }

    maxButton->id = LIB_WINDOW_ID_MAXIMIZE;
    maxButton->style = (maxButton->style & ~0x11u) | 0x20u;
    window->style &= ~0x200u;
    style = window->style | LIB_WINDOW_STYLE_MAXIMIZE;
    window->style = style;
    maxButton->style |= style & LIB_WINDOW_STYLE_SKIN;
    style &= ~LIB_WINDOW_STYLE_SKIN;
    /* The placement bits are cleared while the window is resized and moved; the saved style is restored below. */
    window->style &= ~(LIB_WINDOW_STYLE_RIGHT | LIB_WINDOW_STYLE_BOTTOM);

    Lib_WindowResize(window, window->size_limits[2], window->size_limits[3], 1);
    Lib_WindowMoveTo(window, LIB_WINDOW_POS_CENTER, LIB_WINDOW_POS_CENTER);

    window->style = style;
    Lib_WindowItemSetStyleBits(window, LIB_WINDOW_ID_CLIENT, LIB_ITEM_STYLE_NO_PRESS);
    Lib_WindowItemSetId(window, LIB_WINDOW_ID_CLIENT, 0x7000000au);
    Lib_WindowItemSetEnabled(window, LIB_WINDOW_ID_GRIP, 0);

    g_libWindowsDirty = 1u;
    return 1u;
}
