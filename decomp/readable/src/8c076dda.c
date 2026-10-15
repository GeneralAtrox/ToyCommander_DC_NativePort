#include "game.h"

/* Adds a list box item to the window and returns its LibListView (NULL when the allocation fails). With
 * LIB_LISTBOX_STYLE_SCROLLBAR the last column is a scroll bar on first_visible. */
LibListView *Lib_ListBoxCreate(LibWindow *window, s32 id, s32 x, s32 y, s32 w, s32 h, u32 style, const char *text, const char **texts, s32 count, u32 color1, u32 color2)
{
    LibListView *list;
    LibWinItem *item;
    LibWinItem *scroll_item;
    LibWinItem *list_item;
    s32 scroll_max;

    list = (LibListView *)Mem_AllocAligned((u32)sizeof(LibListView));
    if (list == NULL) {
        return NULL;
    }

    list->window = window;
    list->texts = texts;
    list->text_colors = NULL;
    list->count = count;
    list->selected = 0;
    list->cursor = 0;
    list->first_visible = 0;
    list->owner = NULL;
    list->bar_color = color1;
    list->selected_text_color = LIB_LISTBOX_SELECTED_TEXT_COLOR;

    /* The scroll bar takes the last column. */
    if (style & LIB_LISTBOX_STYLE_SCROLLBAR) {
        w = w - 1;
    }

    item = Lib_WindowAddItem(window, x, y, w, h);
    item->style = (style & ~LIB_LISTBOX_STYLE_SCROLLBAR) | LIB_LISTBOX_ITEM_STYLE;
    Lib_WinItemSetText(item, text);

    item->id = id;
    item->type = LIB_ITEM_LISTBOX;
    item->data = list;
    item->color = color1;
    item->color_normal = color1;
    item->color2 = color2;
    item->color2_normal = color2;

    if (style & LIB_LISTBOX_STYLE_SCROLLBAR) {
        scroll_max = list->count - list->visible_count;
        Lib_WindowAddScrollBar(window, id, x + w, y, 1, h, LIB_LISTBOX_SCROLLBAR_STYLE,
                               g_strListBoxScrollText, &list->first_visible, 1, 0, scroll_max,
                               color1, color2);

        scroll_item = Lib_WindowFindItemByType(window, id, LIB_ITEM_SCROLLBAR);
        if (scroll_item != NULL) {
            scroll_item->style &= ~LIB_ITEM_STYLE_FOCUSABLE;
        }
    }

    list_item = Lib_WindowFindItemByType(window, id, LIB_ITEM_LISTBOX);
    Lib_ListBoxLayout(window, list_item);

    return list;
}
