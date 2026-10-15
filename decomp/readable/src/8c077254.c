#include "game.h"

/* A mouse button is held: close the window, dropping capture if it has it. */
void Lib_MsgBoxOnEvent(LibWindow *window)
{
    if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) == 0) {
        return;
    }
    if (window == g_libCaptureWindow) {
        Lib_WindowReleaseCapture();
    }
    window->style |= LIB_WINDOW_STYLE_CLOSED;
    g_libWindowsDirty = 1;
}
