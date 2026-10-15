#include "game.h"

/* True when the path was not given (NULL) or matches the text already stored for it. */
static s32 PathUnchanged(const char *path, const char *stored)
{
    if (path == NULL) {
        return 1;
    }
    return Str_CompareEntry(path, stored) == 0;
}

/* Lists dir (and its file pattern) into the browser and hands the entries to its list box. */
void Lib_FileBrowserSetPath(LibFileBrowser *browser, const char *dir, const char *pattern)
{
    u32 *entry_words;
    u32 names_base;
    s32 count;
    s32 i;

    if (PathUnchanged(dir, browser->dir) && PathUnchanged(pattern, browser->patterns)) {
        return;
    }
    if (Fs_ChangeDir(dir) == 0) {
        return;
    }

    if (dir != NULL) {
        Shc_StrCpyUnaligned(browser->dir, dir, 0);
    }
    if (pattern != NULL) {
        Shc_StrCpyUnaligned(browser->patterns, pattern, 0);
    }

    browser->names_used = 0;
    browser->item_count = 0;
    browser->unknown_204 = 0;
    browser->dir_count = 0;
    browser->entry_count = 0;
    browser->selection = -1;

    if (browser->flags & LIB_FILEBROWSER_FILES) {
        Lib_FileBrowserScanFiles(browser);
    }
    if (browser->flags & LIB_FILEBROWSER_DIRS) {
        Lib_FileBrowserScanDirs(browser);
    }

    /* The scans store name offsets; once the list box points at the entries, make them addresses. */
    entry_words = (u32 *)browser->entries.data;
    names_base = (u32)(uintptr_t)browser->names.data;
    browser->list->texts = (const char **)browser->entries.data;
    count = browser->item_count;
    for (i = 0; i < count; i++) {
        entry_words[i] += names_base;
    }

    Lib_ListBoxSetCount(browser->window, browser->id, browser->item_count);
    Lib_ListBoxSetTextColors(browser->list, (u32 *)browser->colors.data);
    Lib_FileBrowserSelectFromDir(browser);
}
