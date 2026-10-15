#include "game.h"

/* Returns the extension of path (in g_pathResult) if ext_list is empty, lists the special entry, or has an
 * entry equal to that extension; NULL if path is empty or no entry matches. */
char *Path_MatchExtList(const char *path, const char *ext_list)
{
    char item[PATH_MAX_LEN];
    const char *entry;
    char *dot;

    if (path == NULL || *path == '\0')
        return NULL;

    Path_Split(path, NULL, NULL, NULL, g_pathResult);

    if (ext_list == NULL || *ext_list == '\0')
        return g_pathResult;

    entry = Str_NextListItem(ext_list, item);
    if (entry == NULL)
        return NULL;

    for (;;) {
        /* the unnamed string 0x3b8 bytes into g_strResBufSounds: an entry equal to it accepts any extension */
        if (Str_CompareNoCase(item, g_strResBufSounds + 0x3b8) == 0)
            return g_pathResult;

        /* the entry's extension starts at its first '.' */
        dot = item;
        while (*dot != '\0' && *dot != '.')
            dot++;

        if (*dot != '\0' && Str_CompareNoCase(dot, g_pathResult) == 0) {
            Shc_StrCpyUnaligned(dot, g_pathResult, 0);
            return g_pathResult;
        }

        entry = Str_NextListItem(entry, item);
        if (entry == NULL)
            return NULL;
    }
}
