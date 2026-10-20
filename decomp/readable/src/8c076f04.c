#include "game.h"

/* Index of the list box entry under the point (x, y), or a negative LIB_LISTBOX_HIT_* result. Entries are
 * laid out in rows, and in columns of rows when the item has LIB_ITEM_STYLE_COLUMNS. */
s32 Lib_ListBoxHitTest(LibWinItem *item, f32 x, f32 y)
{
    /* The item's rectangle: box[0] = x0, box[1] = y0, box[4] = x1, box[5] = y1 (filled by
     * Lib_WindowItemGetRect). box[2] and box[3] hold the point. */
    f32 box[6];
    LibListView *list;
    f32 row_height;
    s32 column;
    s32 row;
    s32 last_row;
    s32 index;

    box[2] = x;
    box[3] = y;
    list = (LibListView *)item->data;
    if (list == NULL) {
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

    column = 0;
    if ((item->style & LIB_ITEM_STYLE_COLUMNS) != 0) {
        column = (s32)sh4_ftrc((box[2] - box[0] + 2.0f) / list->bar_width);
    }

    row_height = g_defaultFont.glyph_h + 2.0f;
    row = (s32)sh4_ftrc((box[3] - box[1] - 2.0f) / row_height);
    last_row = list->rows - 1;
    if (row > last_row) {
        row = last_row;
    }

    index = list->first_visible + column * list->rows + row;
    if (index >= list->count) {
        return LIB_LISTBOX_HIT_NONE;
    }
    if (index >= list->first_visible + list->visible_count) {
        return LIB_LISTBOX_HIT_NONE;
    }
    return index;
}
