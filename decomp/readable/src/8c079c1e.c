#include "game.h"

/* Fills the fields that a scroll bar item and its step buttons share. */
static void init_scrollbar_item(LibWinItem *item, s32 id, u32 style, void *data, u32 type, s32 *target, u32 mask, u32 color, u32 focusColor)
{
    item->id = id;
    item->style = style;
    item->data = data;
    item->type = type;
    item->target = target;
    item->mask = mask;
    item->color = color;
    item->color_normal = color;
    item->color2 = focusColor;
    item->color2_normal = focusColor;
}

/* Adds a scroll bar: a LIB_ITEM_SCROLLBAR item between two square step buttons ("-" and "+"). The bar runs
 * vertically when style has LIB_BEVEL_DIR_UP or LIB_BEVEL_DIR_DOWN, else horizontally. */
void Lib_WindowAddScrollBar(LibWindow *window, s32 id, s32 col, s32 row, s32 cols, s32 rows, u32 style, const char *text, s32 *target, s32 step, s32 min, s32 max, u32 color, u32 focusColor)
{
    s32 vertical;
    s32 square;
    s32 length;
    s32 downAtFar;
    s32 farCol;
    s32 farRow;
    s32 downCol;
    s32 downRow;
    s32 upCol;
    s32 upRow;
    u32 buttonStyle;
    u32 upStyle;
    u32 upDir;
    LibWinItem *bar;
    LibWinItem *downButton;
    LibWinItem *upButton;

    vertical = (style & LIB_SCROLLBAR_VERTICAL_MASK) != 0;
    /* A step button is a square as thick as the bar. */
    square = vertical ? cols : rows;
    /* The bar takes what the two buttons leave along its length. */
    length = (vertical ? rows : cols) - 2 * square;

    if (vertical) {
        bar = Lib_WindowAddItem(window, col, row + square, cols, length);
    } else {
        bar = Lib_WindowAddItem(window, col + square, row, length, rows);
    }
    init_scrollbar_item(bar, id, (LIB_SCROLLBAR_BAR_STYLE_SET | style) & LIB_SCROLLBAR_BAR_STYLE_KEEP,
                        (void *)text, LIB_ITEM_SCROLLBAR, target, (u32)step, color, focusColor);

    /* The "-" button goes at the far end when the direction bit says so; "+" takes the other end. */
    downAtFar = vertical ? (style & LIB_BEVEL_DIR_DOWN) != 0 : (style & LIB_BEVEL_DIR_RIGHT) != 0;
    farCol = vertical ? col : col + cols - rows;
    farRow = vertical ? row + rows - cols : row;
    downCol = downAtFar ? farCol : col;
    downRow = downAtFar ? farRow : row;
    upCol = downAtFar ? col : farCol;
    upRow = downAtFar ? row : farRow;

    /* Every button style has LIB_ITEM_STYLE_ARROW set, which also sets 0x00800000. */
    buttonStyle = ((style & LIB_SCROLLBAR_BUTTON_STYLE_KEEP) | LIB_SCROLLBAR_BUTTON_STYLE_SET) | 0x00800000u;

    downButton = Lib_WindowAddItem(window, downCol, downRow, square, square);
    init_scrollbar_item(downButton, id, buttonStyle, (void *)g_strScrollBarDown, LIB_ITEM_STEP_DOWN,
                        target, (u32)min, color, focusColor);
    *(f32 *)&downButton->extra = LIB_SCROLLBAR_BUTTON_LIMIT;

    /* "+" points the other way: on a vertical bar it flips UP and DOWN; on a horizontal bar it gets RIGHT
     * unless "-" is at the far end. */
    if (vertical) {
        upDir = downAtFar ? LIB_BEVEL_DIR_UP : LIB_BEVEL_DIR_DOWN;
    } else {
        upDir = downAtFar ? 0 : LIB_BEVEL_DIR_RIGHT;
    }
    upStyle = (buttonStyle & ~(u32)LIB_BEVEL_DIR_MASK) | upDir;

    upButton = Lib_WindowAddItem(window, upCol, upRow, square, square);
    init_scrollbar_item(upButton, id, upStyle, (void *)g_strScrollBarUp, LIB_ITEM_STEP_UP,
                        target, (u32)max, color, focusColor);
    *(f32 *)&upButton->extra = LIB_SCROLLBAR_BUTTON_LIMIT;
}
