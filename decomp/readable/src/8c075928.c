#include "game.h"

/* Each sort entry holds an offset from g_libFileBrowserSortNames; returns the name it points at. */
static const char *FileBrowserSortName(const void *entry)
{
    const char *base = g_libFileBrowserSortNames;
    u32 offset = *(const u32 *)entry;

    return (const char *)(uintptr_t)((u32)(uintptr_t)base + offset);
}

/* qsort comparator for the file browser: compares two sort entries by name, ignoring case. */
s32 Lib_FileBrowserCompareNames(const void *a, const void *b)
{
    const char *nameA = FileBrowserSortName(a);
    const char *nameB = FileBrowserSortName(b);

    return Str_CompareNoCase(nameA, nameB);
}
