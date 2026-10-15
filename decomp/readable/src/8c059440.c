#include "game.h"

/* Looks up the two splitter panes in the popup window. If both exist, reads their rects into
 * dlg->split_rect, then pulls the left edge of the first pane in and the right edge of the second out by 2. */
void FileDlg_UpdateSplitter(FileDialog *dlg)
{
    LibWindow *window = (LibWindow *)dlg->window;
    LibWinItem *pane;
    LibWinItem *pane2;
    f32 scratch;

    pane = Lib_WindowFindItemByType(window, (s32)FILEDLG_PANE_ID, 0x800u);
    pane2 = Lib_WindowFindItemByType(window, (s32)FILEDLG_PANE2_ID, 0x1000u);
    if (pane == NULL || pane2 == NULL) {
        return;
    }

    Lib_WindowItemGetRect(pane, &scratch, &scratch, &dlg->split_rect[0], &scratch);
    Lib_WindowItemGetRect(pane2, &dlg->split_rect[2], &dlg->split_rect[1], &scratch, &dlg->split_rect[3]);

    dlg->split_rect[0] = dlg->split_rect[0] - 2.0f;
    dlg->split_rect[2] = dlg->split_rect[2] + 2.0f;
}
