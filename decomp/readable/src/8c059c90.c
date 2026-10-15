#include "game.h"

/* Lays out the file dialog's grid: fixed items on the first and last rows, list cells in between.
 * Then records the grid's row count and scroll step in the pane window. */
void FileDlg_LayoutGrid(LibWindow *window, s32 col, s32 row, s32 cols, s32 rows)
{
    LibWindow *dialog = window;
    LibWindow *pane;
    u32 left = (u32)col;
    u32 top = (u32)row;
    u32 width = (u32)cols;
    u32 height = (u32)rows;
    u32 right;
    u32 col_local;
    u32 row_local;
    u32 id;
    u32 wrapped = 0u;
    f32 divisor;
    f32 ratio;

    pane = (LibWindow *)(uintptr_t)(u32)Lib_WindowItemGetValue(dialog, 0x70000008);
    if (pane == NULL) {
        return;
    }

    col_local = left;
    row_local = top;
    Lib_WindowItemSetGridRect(dialog, 0x70000010, left, top, 3, 1);
    Lib_WindowItemSetGridRect(dialog, 0x7000000c, left + 3u, top, width - 3u, 1);
    row_local = top + 1u;
    Lib_WindowItemSetGridRect(dialog, 0x70000011, left, row_local, 3, 1);

    right = left + width;
    id = right - 1u;
    if ((*(u32 *)((u8 *)pane + 0x59c) & 0x40u) == 0u) {
        Lib_WindowItemSetGridRect(dialog, 0x7000000e, id, row_local, 1, 1);
        id = id - 1u;
    }
    if (*(u32 *)((u8 *)pane + 0x568) != 0u) {
        Lib_WindowItemSetGridRect(dialog, 0x7000000b, id, row_local, 1, 1);
        id = id - 1u;
    }
    if ((*(u32 *)((u8 *)pane + 0x59c) & 0x100u) != 0u) {
        id = id - 1u;
        Lib_WindowItemSetGridRect(dialog, 0x70000012, id, row_local, 2, 1);
        id = id - 1u;
    }
    id = id - left - 2u;
    Lib_WindowItemSetGridRect(dialog, 0x7000000d, left + 3u, row_local, id, 1);
    row_local = row_local + 1u;
    if (*(u32 *)((u8 *)pane + 0x568) != 0u) {
        Lib_WindowResize((LibWindow *)(uintptr_t)*(u32 *)((u8 *)pane + 0x554), width - 5u, 3, 1);
    }

    if ((*(u32 *)((u8 *)pane + 0x59c) & 0x10u) == 0u) {
        /* Cells 0x70000013..0x7000002c fill the grid left to right, wrapping at the right edge. */
        for (id = 0x70000013u; id < 0x7000002du; id = id + 1u) {
            if (Lib_WindowItemSetGridRect(dialog, id, col_local, row_local, 1, 1) != 0) {
                col_local = col_local + 1u;
                wrapped = 0u;
                if ((s32)col_local >= (s32)right && (s32)id < 0x7000002c) {
                    col_local = 0u;
                    wrapped = 1u;
                    row_local = row_local + 1u;
                }
            }
        }
        if (wrapped == 0u) {
            row_local = row_local + 1u;
        }
    }

    *(u32 *)((u8 *)pane + 0x57c) = row_local;
    divisor = *(f32 *)((u8 *)pane + 0x574);
    ratio = (f32)cols / divisor;
    *(u32 *)((u8 *)pane + 0x570) = (u32)sh4_ftrc(ratio);
    FileDlg_SetPaneRect((FileDialog *)pane, col, cols, top + height - row_local - 1u);
    Lib_WindowItemSetGridRect(dialog, 0x7000000f, left, top + height - 1u, width, 1);
}
