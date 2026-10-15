#include "game.h"

/* Re-places the splitter and popup of the debug file dialog, if its pane exists in this window. */
void FileDlg_UpdateRects(LibWindow *window)
{
    FileDialog *dlg;
    s32 paneValue;

    paneValue = Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    if (paneValue == 0) {
        return;
    }

    dlg = (FileDialog *)(uintptr_t)paneValue;
    FileDlg_UpdateSplitter(dlg);
    FileDlg_PlacePopup(dlg);
}
