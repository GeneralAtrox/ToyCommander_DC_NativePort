/* S57: adding window items and the list box control.
 * Lib_WindowAddItem appends a zeroed LibWinItem (s39.h) to window->items (reallocated one larger) with its
 * rectangle from grid cells: x0 = window->rect[0] + col * cell width + a literal offset, where a cell is
 * LIB_WINDOW_CELL_SCALE (s39.h) times g_defaultFont.glyph_w / glyph_h (S18's FontSheet). The Lib_WindowAdd*
 * functions then fill the item: id, type (LIB_ITEM_*), style, text (Lib_WinItemSetText), colours (color and
 * color_normal = color, color2 and color2_normal = focusColor).
 * A list box is an item of type LIB_ITEM_LISTBOX whose data is a LibListView (sdk_lib.h). */
#ifndef S57_H
#define S57_H

/* Item types of a scroll bar (Lib_WindowAddScrollBar: a LIB_ITEM_SCROLLBAR bar, then two step buttons). */
#define LIB_ITEM_STEP_DOWN 0x20 /* text "-": steps target towards its mask (the minimum) */
#define LIB_ITEM_STEP_UP 0x40   /* text "+": steps target towards its mask (the maximum) */

/* Lib_WindowAddScrollBar's style: the bar is vertical when one of LIB_BEVEL_DIR_UP / DIR_DOWN (s41.h) is set,
 * else horizontal; LIB_BEVEL_DIR_RIGHT puts the "-" button at the far end. */
#define LIB_SCROLLBAR_VERTICAL_MASK 0x30u
#define LIB_SCROLLBAR_BAR_STYLE_SET 0x00120200u   /* or-ed into the bar's style */
#define LIB_SCROLLBAR_BAR_STYLE_KEEP 0xfbffffffu  /* then and-ed (LIB_ITEM_STYLE_ARROW cleared) */
#define LIB_SCROLLBAR_BUTTON_STYLE_KEEP 0x7fcfffffu
#define LIB_SCROLLBAR_BUTTON_STYLE_SET 0x24000240u
#define LIB_SCROLLBAR_BUTTON_LIMIT 2048.0f        /* the step buttons' LibWinItem.extra (an f32) */

/* Lib_WindowAddButton: or-ed into the style (LIB_ITEM_STYLE_NO_FRAME | LIB_ITEM_STYLE_NO_PRESS). */
#define LIB_BUTTON_STYLE_BITS 0x1002u

/* Lib_WinItemSetText: with LIB_ITEM_STYLE_TEXTURED the text is a texture name (Texture_Load mode 1); when it
 * does not load, the text becomes g_strWinItemNoTexture ("?") and the style bit is cleared. */
#define LIB_WINITEM_TEXTURE_MODE 1

/* ---- list boxes ---- */

/* Lib_ListBoxCreate's style. */
#define LIB_LISTBOX_STYLE_SCROLLBAR 0x00100000u /* the last column is a scroll bar on first_visible */
#define LIB_LISTBOX_ITEM_STYLE 0x80820202u       /* or-ed into the list item's style */
#define LIB_LISTBOX_SCROLLBAR_STYLE 0x01400010u  /* its scroll bar's style */
#define LIB_LISTBOX_SELECTED_TEXT_COLOR 0xffffffffu

/* LibWinItem.style of a list box: entries laid out in columns of rows (Lib_ListBoxLayout). */
#define LIB_ITEM_STYLE_COLUMNS 0x4000

/* Lib_ListBoxHitTest results (an entry index otherwise). */
#define LIB_LISTBOX_HIT_NONE (-1)  /* no list, or past the entries shown */
#define LIB_LISTBOX_HIT_LEFT (-2)
#define LIB_LISTBOX_HIT_RIGHT (-3)
#define LIB_LISTBOX_HIT_ABOVE (-4)
#define LIB_LISTBOX_HIT_BELOW (-5)

/* Lib_WindowItemGetRect: without LIB_ITEM_STYLE_NO_FRAME the rectangle is inset by a literal; with NO_FRAME and
 * LIB_ITEM_STYLE_FOCUS_FRAME (s41.h) by one pixel. A NULL item gives the screen (g_screenWidth, g_screenHeight). */
#define LIB_ITEM_FOCUS_INSET 1.0f

#endif
