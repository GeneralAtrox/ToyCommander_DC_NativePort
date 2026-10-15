#include "game.h"

/* strlen(s), capped at max. strlen is called again only when the first result is below max. */
static u32 clamped_strlen(const char *s, u32 max)
{
    if (strlen(s) >= max) {
        return max;
    }
    return strlen(s);
}

/* Splits a path into drive, directory, file name and extension. A NULL output is skipped.
 * The directory runs from the first separator to the last one (text before the first separator is not copied);
 * ".." components are kept, with a separator appended to the directory after each. */
void Path_Split(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    char buf[284] = { 0 };   /* scratch copy of path; every search and split below works on it */
    char *colon;
    char *rest;
    char *sep;
    char *scan;
    char *seg;
    char *out;
    char *dot;
    char *ext_dot;
    u32 dir_len;
    u32 n;
    s32 last;

    Shc_StrCpyUnaligned(buf, path, (u32)(uintptr_t)path);

    colon = strchr(buf, ':');
    if (colon == NULL) {
        if (drive != NULL) {
            drive[0] = '\0';
        }
        rest = buf;
    } else {
        if (drive != NULL && colon != buf) {
            drive[0] = buf[0];
            drive[1] = ':';
            drive[2] = '\0';
        }
        rest = colon + 1;
    }

    sep = strchr(rest, '\\');
    if (sep == NULL) {
        sep = strchr(rest, '/');
    }

    /* Copy the directory: the text from each separator up to the next one. */
    out = dir;
    dir_len = 0;
    seg = rest;
    if (sep != NULL) {
        seg = sep;
        scan = sep;
        while (*scan != '\0') {
            scan++;
            if (dir != NULL) {
                /* at most PATH_MAX_LEN - 1 characters in all */
                while (seg != scan && dir_len < PATH_MAX_LEN - 1) {
                    *out = *seg;
                    out++;
                    seg++;
                    dir_len++;
                }
            } else {
                seg = scan;
            }
            while (*scan != '\0' && *scan != '\\' && *scan != '/') {
                scan++;
            }
        }
    }
    if (dir != NULL) {
        *out = '\0';
    }

    /* seg is now the rest after the last separator: the file name and extension. */
    if (fname != NULL) {
        n = clamped_strlen(seg, 254);
        strncpy(fname, seg, n + 1);
        seg = fname;
    }

    ext_dot = NULL;
    dot = strchr(seg, '.');
    while (dot != NULL) {
        if (fname != NULL) {
            *dot = '\0';
        }
        if (dot[1] == '.') {
            /* ".." keeps a separator after the directory so the next name can be appended */
            if (dir != NULL) {
                last = (s32)strlen(dir) - 1;
                if (last > 0 && dir[last] != '\\' && dir[last] != '/') {
                    dir[last + 1] = '\\';
                    dir[last + 2] = '\0';
                }
                strcat(dir, g_strNullTexture + 0x694);
            }
            dot = strchr(dot + 2, '.');
        } else {
            if (ext == NULL) {
                return;
            }
            /* the extension starts at the last single dot */
            ext_dot = dot;
            dot = strchr(dot + 1, '.');
        }
    }

    if (ext_dot != NULL) {
        ext[0] = '.';
        n = clamped_strlen(ext_dot + 1, 253);
        strncpy(ext + 1, ext_dot + 1, n + 1);
    } else if (ext != NULL) {
        ext[0] = '\0';
    }
}
