#include "game.h"

/* Lists the files (and directories, when the pattern list finds them) that match browser->patterns into the
 * browser's entries, appended after the entries already there, then sorts this scan's file entries by name. */
void Lib_FileBrowserScanFiles(LibFileBrowser *browser)
{
    char pattern[PATH_MAX_LEN];
    FindData find;
    const char *list;
    const char *name;
    s32 first_item;
    s32 handle;
    s32 found;
    s32 i;

    first_item = browser->item_count;

    if (browser->patterns[0] != '\0') {
        list = Str_NextListItem(browser->patterns, pattern);
    } else {
        /* No patterns given: match everything, "*.*". */
        for (i = 0; i < 4; i++) {
            pattern[i] = g_strFileBrowserAllFiles[i];
        }
        list = browser->patterns;
    }
    browser->entry_count = 0;

    while (list != NULL) {
        if (g_fsUseGdrom != 0) {
            handle = Fs_DirFindFirst(pattern, &find);
        } else {
            handle = Fs_FindFirst(pattern, &find);
        }

        if (handle != LIB_FIND_END) {
            do {
                if ((find.attrib & LIB_FIND_ATTR_DIR) == 0) {
                    if ((browser->flags & LIB_FILEBROWSER_BASE_NAMES) != 0) {
                        name = Path_GetBaseName(find.name);
                    } else {
                        name = find.name;
                    }
                    Lib_FileBrowserAddEntry(browser, name, browser->file_color);
                    browser->entry_count++;
                }

                if (g_fsUseGdrom == 0) {
                    found = Fs_FindNext(handle, &find);
                } else {
                    found = Fs_DirFindNext((void *)(uintptr_t)(u32)handle, &find);
                }
            } while (found == 0);

            if (g_fsUseGdrom == 0) {
                fn_8c06ef32((u32)handle);
            } else {
                Fs_DirFindClose();
            }
        }

        list = Str_NextListItem(list, pattern);
    }

    if ((browser->flags & LIB_FILEBROWSER_SORT) != 0 && browser->entry_count > 1) {
        u32 sort_base;

        g_libFileBrowserSortNames = (const char *)browser->names.data;
        sort_base = (u32)(uintptr_t)browser->entries.data
            + (u32)first_item * (u32)browser->entries.elem_size;
        fn_8c094960(sort_base, 4u, (u32)(uintptr_t)Lib_FileBrowserCompareNames,
                    (u32)browser->entry_count);
    }
}
