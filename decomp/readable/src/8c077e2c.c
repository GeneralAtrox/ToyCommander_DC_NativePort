#include "game.h"

/* Presses or releases a window item. A pressed item swaps to its pressed colours once; releasing it restores
 * them, and a window that is not the active one forgets its pressed item. */
void Lib_WindowItemSetPressed(LibWindow *window, LibWinItem *item, s32 pressed)
{
    LibWindow *window_spill = window;

    (void)&window_spill;

    if (item->style & LIB_ITEM_STYLE_NO_PRESS) {
        return;
    }

    if (pressed != 0) {
        if (item->style & LIB_ITEM_STYLE_PRESSED) {
            return;
        }
        Lib_WinItemSwapColors(item);
        item->style |= LIB_ITEM_STYLE_PRESSED;
        return;
    }

    if (item->style & LIB_ITEM_STYLE_PRESSED) {
        Lib_WinItemSwapColors(item);
        item->style &= ~LIB_ITEM_STYLE_PRESSED;
    }

    if (window != g_libActiveWindow) {
        window->pressed_index = -1;
    }

    Lib_WindowCancelPress();
}
