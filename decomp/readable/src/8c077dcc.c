#include "game.h"

/* Cancels a button press in progress: releases the active window's pressed item, un-presses the held item and
 * clears the press, resize, drag and capture state. */
void Lib_WindowCancelPress(void)
{
    LibWindow *window;
    LibWinItem *item;

    window = g_libActiveWindow;
    if (window != NULL) {
        window->pressed_index = -1;
        g_libActiveWindow = NULL;
    }

    if (g_libPressedItemId >= 0) {
        item = g_libPressedItem;
        if (item != NULL) {
            if ((item->style & LIB_ITEM_STYLE_PRESSED) != 0u) {
                Lib_WinItemSwapColors(item);
                item = g_libPressedItem;
                item->style &= ~(u32)LIB_ITEM_STYLE_PRESSED;
            }
            g_libPressedItem = NULL;
        }
    }

    g_libPressedItemId = LIB_WINDOW_HIT_OUTSIDE;
    g_libResizeWindow = NULL;
    g_libDragWindow = NULL;
    g_fileDlgPreviewIndex = -1;
    g_libCaptureWindow = NULL;
}
