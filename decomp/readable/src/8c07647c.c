#include "game.h"

/* Returns the name of the list's selected entry, or the empty string when nothing valid is selected. */
const char *Lib_FileBrowserGetSelectedName(LibFileBrowser *browser)
{
    LibListView *list = browser->list;
    LibGrowBuf *entries;
    s32 selected;

    if (!list) {
        return g_strFileBrowserEmpty;
    }
    selected = list->selected;
    if (selected < 0 || selected >= list->count) {
        return g_strFileBrowserEmpty;
    }
    entries = &browser->entries;
    return *(const char **)((u8 *)entries->data + (u32)selected * (u32)entries->elem_size);
}
