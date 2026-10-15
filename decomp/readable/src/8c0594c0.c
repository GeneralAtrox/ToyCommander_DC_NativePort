#include "game.h"

/* Stores the grid rect for the dialog's pane(s). In two-pane mode the left pane keeps split_cols columns
 * (at least 3, at most cols - 3) and the right pane gets the remaining columns; then the splitter is updated. */
void FileDlg_SetPaneRect(FileDialog *dlg, s32 col, s32 cols, s32 rows)
{
    LibWindow *window;
    s32 split_cols;
    s32 right_cols;

    window = dlg->window;
    if (dlg->split_cols < 3) {
        dlg->split_cols = 3;
    }
    dlg->col = col;
    dlg->cols = cols;
    dlg->rows = rows;

    if ((dlg->flags & FILEDLG_SINGLE_PANE) != 0) {
        Lib_WindowItemSetGridRect(window, FILEDLG_PANE_ID, col, dlg->row, cols, rows);
        return;
    }

    if (dlg->split_cols > cols - 3) {
        dlg->split_cols = cols - 3;
    }
    split_cols = dlg->split_cols;
    Lib_WindowItemSetGridRect(window, FILEDLG_PANE_ID, col, dlg->row, split_cols, rows);

    right_cols = cols - split_cols;
    Lib_WindowItemSetGridRect(window, FILEDLG_PANE2_ID, col + split_cols, dlg->row, right_cols, rows);

    FileDlg_UpdateSplitter(dlg);
}
