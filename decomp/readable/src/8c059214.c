#include "game.h"

/* Moves the highlight between the two file dialog panes: the focused pane gets
 * its style bit set and the other pane gets it cleared. */
void FileDlg_SwapFocus(FileDialog *dlg)
{
    if (dlg->focus_id == FILEDLG_PANE_ID) {
        Lib_WindowItemSetStyleBits((LibWindow *)dlg->window, FILEDLG_PANE_ID, 0x00010000u);
        Lib_WindowItemClearStyleBits((LibWindow *)dlg->window, FILEDLG_PANE2_ID, 0x00010000u);
        return;
    }
    Lib_WindowItemClearStyleBits((LibWindow *)dlg->window, FILEDLG_PANE_ID, 0x00010000u);
    Lib_WindowItemSetStyleBits((LibWindow *)dlg->window, FILEDLG_PANE2_ID, 0x00010000u);
}
