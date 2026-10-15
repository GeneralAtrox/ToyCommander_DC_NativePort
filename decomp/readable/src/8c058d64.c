#include "game.h"

/* Lays out the file dialog's items: a grid in the upper rows, then two items side by side in the bottom two rows,
 * split at half of the window's columns. */
void FileDlg_Layout(LibWindow *window)
{
    s32 cols;
    s32 rows;
    s32 half;

    rows = *(s32 *)((u8 *)window + 0x28);
    cols = *(s32 *)((u8 *)window + 0x24);
    FileDlg_LayoutGrid(window, 0, 1, cols, rows - 3);

    rows = *(s32 *)((u8 *)window + 0x28);
    cols = *(s32 *)((u8 *)window + 0x24);
    half = cols / 2;
    Lib_WindowItemSetGridRect(window, 2, 0, rows - 2, half, 2);

    rows = *(s32 *)((u8 *)window + 0x28);
    cols = *(s32 *)((u8 *)window + 0x24);
    half = cols / 2;
    Lib_WindowItemSetGridRect(window, 3, half, rows - 2, cols - half - 1, 2);
}
