#include "game.h"

/* Sets the per-entry text colours of a list box; NULL list is ignored. */
void Lib_ListBoxSetTextColors(LibListView *list, u32 *colors)
{
    if (list == 0) {
        return;
    }
    list->text_colors = colors;
}
