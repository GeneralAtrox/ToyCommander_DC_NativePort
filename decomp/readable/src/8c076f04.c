#include "game.h"

/* Index of the list box entry under (x, y) in item, or a LIB_LISTBOX_HIT_* code. Entries run down the
 * columns of a list with the LIB_ITEM_STYLE_COLUMNS style, counting from the view's first entry. */
s32 Lib_ListBoxHitTest(LibWinItem *item, f32 x, f32 y)
{
    /* box[0..1] = the item's top-left, box[2..3] = the point, box[4..5] = the bottom-right */
    f32 box[6];
    LibListView *list;
    u32 column;
    u32 row;
    u32 index;
    u32 firstIndex;
    u32 endIndex;
    u32 entryCount;
    u32 rowsPerColumn;
    u32 lastRow;
    f32 cellWidth;
    f32 cellHeight;

    box[2] = x;
    box[3] = y;

    list = (LibListView *)item->data;
    if (list == 0) {
        return LIB_LISTBOX_HIT_NONE;
    }

    Lib_WindowItemGetRect(item, &box[0], &box[1], &box[4], &box[5]);

    if (box[0] > box[2]) {
        return LIB_LISTBOX_HIT_LEFT;
    }
    if (box[2] > box[4]) {
        return LIB_LISTBOX_HIT_RIGHT;
    }
    if (box[1] > box[3]) {
        return LIB_LISTBOX_HIT_ABOVE;
    }
    if (box[3] > box[5]) {
        return LIB_LISTBOX_HIT_BELOW;
    }

    column = 0u;
    if (item->style & LIB_ITEM_STYLE_COLUMNS) {
        cellWidth = *(f32 *)((u8 *)list + 0x28);
        column = (u32)sh4_ftrc(((box[2] - box[0]) + 2.0f) / cellWidth);
    }

    cellHeight = g_defaultFont.glyph_h + 2.0f;
    rowsPerColumn = *(u32 *)((u8 *)list + 0x24);
    row = (u32)sh4_ftrc(((box[3] - box[1]) - 2.0f) / cellHeight);
    lastRow = rowsPerColumn - 1u;
    if ((s32)row > (s32)lastRow) {
        row = lastRow;
    }

    firstIndex = *(u32 *)((u8 *)list + 0x18);
    index = row + column * rowsPerColumn + firstIndex;

    entryCount = *(u32 *)((u8 *)list + 0x0c);
    if ((s32)index >= (s32)entryCount) {
        return LIB_LISTBOX_HIT_NONE;
    }

    endIndex = firstIndex + *(u32 *)((u8 *)list + 0x1c);
    if ((s32)index >= (s32)endIndex) {
        return LIB_LISTBOX_HIT_NONE;
    }

    return (s32)index;
}
