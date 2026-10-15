#include "game.h"

/* Str_CompareNoCaseN takes its arguments in register order: r0 is the entry, r1 the file name, r2 the length. */
static s32 compare_entry_name(const char *entry, const char *file_name, u32 len)
{
    return Str_CompareNoCaseN((u32)(uintptr_t)entry, file_name, (const char *)(uintptr_t)len);
}

/* Selects the entry of the browser's list whose file name equals name (ignoring case). Nothing is selected
 * (index -1) when name is NULL, is the placeholder entry, or matches no entry. */
void Lib_FileBrowserSelectByName(LibFileBrowser *browser, const char *name)
{
    char file_name[PATH_MAX_LEN];
    const char **entry_names;
    u32 name_len;
    s32 selected = -1;
    s32 i;

    if (name != NULL && Str_CompareEntry(name, g_strFileBrowserEmpty) != 0) {
        Shc_StrCpyUnaligned(file_name, Path_GetFileName(name), (u32)(uintptr_t)browser);
        name_len = strlen(file_name);
        entry_names = (const char **)browser->entries.data;
        for (i = 0; i < browser->entry_count; i++) {
            if (compare_entry_name(entry_names[i], file_name, name_len) == 0) {
                selected = i;
                break;
            }
        }
    }

    Lib_ListBoxSetSelected(browser->list, selected);
}
