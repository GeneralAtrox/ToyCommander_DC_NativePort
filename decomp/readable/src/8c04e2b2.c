#include "game.h"

/* Finds a file name in the HQR name table. Returns the number of non-empty entries
 * before the first match, or -1 when the archive is not mounted, the table is missing
 * or the name is not found. A leading path or drive separator is skipped. */
s32 HqrFs_FindEntry(const char *name)
{
    char upper[0x100];
    LibTokenList *names;
    const char *base;
    u32 len;
    s32 index;
    u32 i;
    char *entry;

    if (g_hqrMounted == 0) {
        return -1;
    }
    names = g_hqrNames;
    if (names == NULL) {
        return -1;
    }
    if (g_hqrOffsets == NULL) {
        return -1;
    }

    base = name;
    if (name[0] == '\\' || name[0] == '/' || name[0] == ':') {
        base = name + 1;
    }

    len = strlen(base);
    Shc_StrCpyUnaligned(upper, base, (u32)(uintptr_t)base);
    Str_ToUpper(upper);

    index = 0;
    for (i = 0; i < (u32)names->count; i++) {
        entry = names->tokens[i];
        if (entry == NULL) {
            continue;
        }
        if (strncmp(entry, upper, len) == 0) {
            break;
        }
        index++;
    }

    if (index >= g_hqrCount) {
        index = -1;
    }
    return index;
}
