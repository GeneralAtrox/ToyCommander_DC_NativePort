#include "game.h"

/* Selects the list entry whose name matches the last element of the browser's directory path. */
void Lib_FileBrowserSelectFromDir(LibFileBrowser *browser)
{
    char name[PATH_MAX_LEN];
    const char *file_name;
    const char **texts;
    u32 name_len;
    s32 index;

    file_name = Path_GetFileName(browser->dir);
    Shc_StrCpyUnaligned(name, file_name, (u32)(uintptr_t)browser);
    name_len = strlen(name);

    texts = (const char **)browser->entries.data;
    index = 0;
    while (index < browser->entry_count) {
        if (Str_CompareNoCaseN((u32)(uintptr_t)texts[index], name, (const char *)(uintptr_t)name_len) == 0) {
            Lib_ListBoxSetSelected(browser->list, index);
            break;
        }
        index++;
    }
}
