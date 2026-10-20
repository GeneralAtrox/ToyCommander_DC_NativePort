#include "game.h"

/* Makes the file dialog's background item fill the window's whole grid when the window has that item. */
void FileDlg_FitBackground(LibWindow *window)
{
    s32 itemId;
    s32 hasItem;
    s32 cols;
    s32 rows;

    itemId = 0x7000000a;
    hasItem = Lib_WindowItemGetValue(window, itemId);
    if (hasItem == 0) {
        return;
    }
    rows = window->rows;
    cols = window->cols;
    Lib_WindowItemSetGridRect(window, itemId, 0, 0, cols, rows);
}
