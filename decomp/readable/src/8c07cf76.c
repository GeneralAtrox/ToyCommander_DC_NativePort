#include "game.h"

/* Enables or disables one item of a window. If the item's state did not change, a file dialog
 * also enables or disables its dialog items. */
void Lib_WindowItemSetEnabled(LibWindow *window, s32 itemId, s32 enabled)
{
    LibWinItem *item;
    u32 unchanged;

    item = Lib_WindowFindItem(window, itemId);
    unchanged = Lib_WindowItemApplyEnabled(window, item, enabled);
    if (unchanged != 0u) {
        return;
    }
    if ((window->state & LIB_WINDOW_STATE_FILE_DIALOG) == 0u) {
        return;
    }
    FileDlg_EnableItems(window, itemId, (u32)enabled);
}
