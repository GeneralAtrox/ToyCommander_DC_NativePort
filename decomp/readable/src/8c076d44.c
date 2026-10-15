#include "game.h"

/* Selects entry `index` in a list box and scrolls the list so that it is visible. */
void Lib_ListBoxSetSelected(LibListView *list, s32 index)
{
    s32 first;

    if (list == NULL) {
        return;
    }
    list->cursor = index;
    list->selected = index;

    first = list->first_visible;
    if (index >= first && index < first + list->visible_count) {
        return;
    }

    /* Scroll so the selected entry is the top visible one, then clamp to the last page. */
    first = index - 1;
    list->first_visible = first;
    if (first + list->visible_count > list->count) {
        list->first_visible = list->count - list->visible_count;
    }
    if (list->first_visible < 0) {
        list->first_visible = 0;
    }
}
