#include "game.h"

/* Case fold used by the matcher: minus 0x20 when bit 1 of the class table entry is set.
 * The class table has no global name yet; it is reached from g_strNullTexture (+0x2c94). */
static u8 fold_case(u8 c)
{
    const u8 *classes = (const u8 *)g_strNullTexture + 0x2c94;

    if ((classes[c] & 2u) != 0u) {
        return (u8)(c - 0x20u);
    }
    return c;
}

/* Matches name against pattern, ignoring case. '?' takes one name character, '*' takes characters up to the
 * next literal of the pattern. The match succeeds as soon as the pattern ends, so trailing name characters
 * are not checked. */
static s32 name_matches(const char *pattern, const char *name)
{
    u8 pat_char;
    u8 folded;
    u8 next;
    u8 name_char;

    while (*pattern != '\0') {
        pat_char = (u8)*pattern;
        pattern++;
        folded = fold_case(pat_char);
        if (folded == '?') {
            name++;
        } else if (folded == '*') {
            do {
                next = fold_case((u8)*pattern);
                pattern++;
            } while (next == '*' || next == '?');
            if (next == 0) {
                return 1;
            }
            do {
                name_char = (u8)*name;
                name++;
                if (name_char == 0) {
                    return 0;
                }
            } while (fold_case(name_char) != next);
        } else {
            name_char = (u8)*name;
            name++;
            if (fold_case(name_char) != folded) {
                return 0;
            }
        }
    }
    return 1;
}

/* Finds the first entry of the open directory record, from index on, whose name matches g_findPattern, and
 * fills out from it. Returns the entry index, or -1 when there is none. */
s32 Fs_DirFindFrom(s32 index, FindData *out)
{
    s32 i;

    if (index < 0) {
        return -1;
    }
    for (i = index; ; i++) {
        FsDirRec *dirrec = g_findDirRec;
        FsDirEntry *entry;
        char name[PATH_MAX_LEN];

        if (i >= dirrec->count) {
            return -1;
        }
        entry = &dirrec->entries[i];
        Shc_StrCpyUnaligned(name, entry->name, (u32)(uintptr_t)dirrec);

        /* Skip the '.' entry of the first cached directory. */
        if (g_findDirRec == g_dirCache->dirrec && name[0] == '.') {
            continue;
        }

        /* With an extension pattern, a name without a dot gets a string that has no global name yet
         * (reached from g_strNullTexture, +0x6a0). */
        if (g_findPatternExt != NULL && strchr(name, '.') == NULL) {
            strcat(name, (const char *)g_strNullTexture + 0x6a0);
        }

        if (name_matches(g_findPattern, name) == 0) {
            continue;
        }

        out->attrib = (entry->flags & FS_DIRENT_DIRECTORY) != 0 ? 0x10u : 0u; /* 0x10: _A_SUBDIR */
        *(u32 *)&out->unknown_04[0x0] = 0xffffffffu;
        *(u32 *)&out->unknown_04[0x4] = 0xffffffffu;
        *(u32 *)&out->unknown_04[0x8] = 0u;
        out->size = *(u32 *)((u8 *)entry + 0x04); /* FsDirEntry word at +4 is not declared yet */
        Shc_StrCpyUnaligned(out->name, entry->name, 0xffffffffu);
        return i;
    }
}
