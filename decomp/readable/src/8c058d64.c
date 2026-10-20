#include "game.h"

/* Lays out the file dialog's items: a grid for the list, then the two halves of the bottom row. */
void FileDlg_Layout(LibWindow *window)
{
    s32 cols;
    s32 half;

    FileDlg_LayoutGrid(window, 0, 1, window->cols, window->rows - 3);

    cols = window->cols;
    half = (cols + (cols < 0 ? 1 : 0)) >> 1;
    Lib_WindowItemSetGridRect(window, 2, 0, window->rows - 2, half, 2);

    cols = window->cols;
    half = (cols + (cols < 0 ? 1 : 0)) >> 1;
    Lib_WindowItemSetGridRect(window, 3, half, window->rows - 2, cols - half - 1, 2);
}
