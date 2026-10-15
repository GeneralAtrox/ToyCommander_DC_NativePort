#include "game.h"

/* If the window has the background item, make it span the whole window grid (cell 0,0 to cols x rows).
 * LibWindow has no declared cols/rows fields, so they are read at +0x24 and +0x28. */
void FileDlg_FitBackground(LibWindow *window)
{
    s32 itemId = 0x7000000a;
    s32 cols;
    s32 rows;

    if (Lib_WindowItemGetValue(window, itemId) == 0)
    {
        return;
    }
    cols = *(s32 *)((u8 *)window + 0x24);
    rows = *(s32 *)((u8 *)window + 0x28);
    Lib_WindowItemSetGridRect(window, itemId, 0, 0, cols, rows);
}
