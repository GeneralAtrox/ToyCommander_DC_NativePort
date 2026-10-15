#include "game.h"

/* Undoes Lib_WindowMaximize: the maximize item goes back to the client id, the window returns to the rect saved
 * in that item's target, and the saved frame style bits come back. Returns 1 when the window was maximized. */
u32 Lib_WindowUnmaximize(LibWindow *window)
{
    LibWinItem *item;
    LibWinItemSavedRect *saved;
    u32 savedStyle;

    if (window == 0) {
        return 0;
    }

    item = Lib_WindowFindItem(window, LIB_WINDOW_ID_MAXIMIZE);
    if (item == 0) {
        return 0;
    }

    if ((window->style & LIB_WINDOW_STYLE_MAXIMIZE) == 0) {
        return 0;
    }

    saved = (LibWinItemSavedRect *)item->target;
    if (saved == 0) {
        return 0;
    }

    Lib_WindowItemSetId(window, 0x7000000A, LIB_WINDOW_ID_CLIENT);
    Lib_WindowItemClearStyleBits(window, LIB_WINDOW_ID_CLIENT, 2);

    item->id = LIB_WINDOW_ID_6;
    item->style = (item->style & ~(LIB_ITEM_STYLE_PRESSED | 0x20u)) | 0x10u;

    window->style &= ~(u32)LIB_WINDOW_STYLE_MAXIMIZE;
    window->style |= 0x200u;

    savedStyle = (item->style & 0x00020000u) | window->style;

    item->style &= ~0x00020000u;
    window->style &= ~(u32)(LIB_WINDOW_STYLE_RIGHT | LIB_WINDOW_STYLE_BOTTOM);

    Lib_WindowMoveTo(window, *(f32 *)saved, *(f32 *)((u8 *)saved + 0x4));
    Lib_WindowResize(window, *(s32 *)((u8 *)saved + 0x10), *(s32 *)((u8 *)saved + 0x14), 1);

    window->style = savedStyle;

    Mem_FreeAligned(saved);

    Lib_WindowItemSetEnabled(window, LIB_WINDOW_ID_GRIP, 1);

    g_libWindowsDirty = 1;
    return 1;
}
