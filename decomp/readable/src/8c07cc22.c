#include "game.h"

/* Three consecutive items (a bar's slider or gauge and its two followers) share the grid rectangle. */
static void set_bar_cells(LibWindow *window, LibWinItem *item, s32 col, s32 row, s32 cols, s32 rows)
{
    Lib_WindowGridToRect(window, item, col + rows, row, cols - 2 * rows, rows);
    Lib_WindowGridToRect(window, item + 1, col, row, rows, rows);
    Lib_WindowGridToRect(window, item + 2, col + cols - rows, row, rows, rows);
}

/* Progress bars and scroll bars: the item and the two after it, placed by the style bits of each. */
static void set_styled_cells(LibWindow *window, LibWinItem *item, s32 col, s32 row, s32 cols, s32 rows)
{
    u32 style = item->style;
    s32 col_end = col + cols - rows;
    s32 row_mid = row - cols + rows;
    LibWinItem *second = item + 1;
    LibWinItem *third = item + 2;

    if ((style & 0x30u) == 0u) {
        Lib_WindowGridToRect(window, item, col + rows, row, cols - 2 * rows, rows);
    } else {
        Lib_WindowGridToRect(window, item, col, row + cols, cols, rows - 2 * cols);
    }

    if ((style & 0x20u) != 0u) {
        Lib_WindowGridToRect(window, second, col, row_mid, cols, cols);
    } else if ((style & 0x10u) != 0u) {
        Lib_WindowGridToRect(window, second, col, row, cols, cols);
    } else if ((style & 0x8u) != 0u) {
        Lib_WindowGridToRect(window, second, col_end, row, rows, rows);
    } else {
        Lib_WindowGridToRect(window, second, col, row, rows, rows);
    }

    if ((style & 0x20u) != 0u) {
        Lib_WindowGridToRect(window, third, col, row, cols, cols);
    } else if ((style & 0x10u) != 0u) {
        Lib_WindowGridToRect(window, third, col, row_mid, cols, cols);
    } else if ((style & 0x8u) != 0u) {
        Lib_WindowGridToRect(window, third, col, row, rows, rows);
    } else {
        Lib_WindowGridToRect(window, third, col_end, row, rows, rows);
    }
}

/* Value items whose extra word is the float 65536.0f split their cells; other values are placed whole. */
static void set_value_cells(LibWindow *window, LibWinItem *item, s32 col, s32 row, s32 cols, s32 rows)
{
    LibWinItem *second = item + 1;

    if (*(f32 *)&item->extra != 65536.0f) {
        Lib_WindowGridToRect(window, item, col, row, cols, rows);
        return;
    }
    if ((item->style & 0x8u) != 0u) {
        Lib_WindowGridToRect(window, item, col, row, cols - rows, rows);
    } else {
        Lib_WindowGridToRect(window, item, col + rows, row, cols - rows, rows);
    }
    if ((second->style & 0x8u) == 0u) {
        Lib_WindowGridToRect(window, second, col, row, rows, rows);
    } else {
        Lib_WindowGridToRect(window, second, col + cols - rows, row, rows, rows);
    }
}

/* Sets the grid rectangle of the window item with the given id, laid out by the item's type. Returns 1 when
 * the item exists, 0 when it does not. */
s32 Lib_WindowItemSetGridRect(LibWindow *window, s32 itemId, s32 col, s32 row, s32 cols, s32 rows)
{
    LibWinItem *item = Lib_WindowFindItem(window, itemId);
    LibWinItem *scroll_bar;
    u32 type;

    if (item == NULL) {
        return 0;
    }

    type = item->type;
    if (type == LIB_ITEM_BAR_SLIDER || type == LIB_ITEM_BAR_GAUGE) {
        set_bar_cells(window, item, col, row, cols, rows);
        return 1;
    }
    if (type == LIB_ITEM_LISTBOX) {
        /* A scroll bar in the list box leaves one column for itself. */
        scroll_bar = Lib_WindowFindItemByType(window, itemId, LIB_ITEM_SCROLLBAR);
        if (scroll_bar != NULL) {
            cols = cols - 1;
        }
        Lib_WindowGridToRect(window, item, col, row, cols, rows);
        Lib_ListBoxLayout(window, item);
        if (scroll_bar == NULL) {
            return 1;
        }
        set_styled_cells(window, scroll_bar, col + cols, row, 1, rows);
        return 1;
    }
    if (type == LIB_ITEM_BAR_PROGRESS || type == LIB_ITEM_SCROLLBAR) {
        set_styled_cells(window, item, col, row, cols, rows);
        return 1;
    }
    if (type == LIB_ITEM_VALUE) {
        set_value_cells(window, item, col, row, cols, rows);
        return 1;
    }

    Lib_WindowGridToRect(window, item, col, row, cols, rows);
    return 1;
}
