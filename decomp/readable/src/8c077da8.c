#include "game.h"

/* Forgets the window that holds mouse capture and resets the file dialog preview index. */
void Lib_WindowReleaseCapture(void)
{
    g_libCaptureItemId = -1;
    g_libCaptureWindow = 0;
}
