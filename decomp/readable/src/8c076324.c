#include "game.h"

/* The name of entry index in browser->entries (a LibGrowBuf of elem_size-byte slots holding const char *). */
static const char *FileBrowser_EntryName(LibFileBrowser *browser, s32 index)
{
    u8 *slot;

    slot = (u8 *)browser->entries.data + (u32)browser->entries.elem_size * (u32)index;
    return *(const char **)slot;
}

/* Opens the entry selected in the browser's list. An entry after the directories is a path (OPEN_OTHERS):
 * it is listed as is. A directory entry (DIRS) is named "<name>": it is copied without the '<' and the '>',
 * the current directory is changed to it and the list is refilled from the current directory. Returns 1
 * when the browser was refilled, 0 when nothing was opened. */
s32 Lib_FileBrowserOpenSelected(LibFileBrowser *browser)
{
    char path[0x104];
    LibListView *list;
    LibWindow *window;
    const char *name;
    s32 selected;
    s32 total_count;
    u32 length;

    list = browser->list;
    if (list == NULL) {
        return 0;
    }
    selected = list->selected;
    if (selected < browser->entry_count) {
        return 0;
    }

    total_count = (s32)((u32)browser->entry_count + (u32)browser->dir_count);
    if (selected >= total_count) {
        if ((browser->flags & LIB_FILEBROWSER_OPEN_OTHERS) == 0u) {
            return 0;
        }
        Lib_FileBrowserSetPath(browser, FileBrowser_EntryName(browser, selected), NULL);
    } else {
        if ((browser->flags & LIB_FILEBROWSER_DIRS) == 0u) {
            return 0;
        }
        name = FileBrowser_EntryName(browser, selected) + 1;
        Shc_StrCpyUnaligned(path, name, (u32)(uintptr_t)&browser->entries);

        /* Drops the closing '>'; an empty name has none. */
        length = strlen(path);
        if (length > 0u) {
            path[length - 1u] = '\0';
        }

        Fs_ChangeDir(path);

        if (g_fsUseGdrom == 0) {
            Lib_HostGetCwd(path, 0x100);
        } else {
            Fs_GetCurrentDir(path, 0x100);
        }

        if (strlen(path) > 3u) {
            length = strlen(path);
            if (path[length - 1u] != '\\') {
                strcat(path, g_strFileBrowserPathSep);
            }
        }

        Lib_FileBrowserSetPath(browser, path, NULL);
    }

    /* Clears the open-related events of the list's window and sets LIST_REFILLED. */
    window = list->window;
    window->events = (window->events & ~LIB_WINDOW_EVENT_OPEN_CLEAR) | LIB_WINDOW_EVENT_LIST_REFILLED;
    return 1;
}
