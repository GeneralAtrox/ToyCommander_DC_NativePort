#include "game.h"

/* Returns the debug file dialog's pane handle for the window, or NULL if the GUI call gives none. */
FileDialog *FileDlg_Get(void *window)
{
    s32 pane;

    pane = Lib_WindowItemGetValue((LibWindow *)window, FILEDLG_PANE_ID);
    if (pane == 0) {
        return 0;
    }
    return (FileDialog *)(uintptr_t)(u32)pane;
}
