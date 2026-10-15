#include "game.h"

/* Sets the item's value and closes the window; releases the mouse capture first if this window holds it. */
void Lib_MsgBoxAskOnEvent(LibWindow *window, s32 itemId)
{
    if (itemId <= 0) {
        return;
    }

    Lib_WindowItemSetValue(window, 1, itemId);

    if (window == g_libCaptureWindow) {
        Lib_WindowReleaseCapture();
    }

    window->style |= LIB_WINDOW_STYLE_CLOSED;
    g_libWindowsDirty = 1u;
}
