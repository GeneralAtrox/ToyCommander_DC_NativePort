#include "game.h"

/* Copies src to dst with the raw string copy routine. */
static void Path_CopyStr(char *dst, const char *src)
{
    Shc_StrCpyUnaligned(dst, src, 0);
}

/* Builds "drive:dir/fname.ext" in out. Each part is skipped when NULL (or empty for drive and dir).
 * A ':' follows the drive, a '\\' follows the dir, and the extension gets a '.' unless it has one. */
void Path_Make(char *out, const char *drive, const char *dir, const char *fname, const char *ext)
{
    char buf[PATH_MAX_LEN];
    char *cur;
    u32 len;
    char last;

    if (out == NULL) {
        return;
    }
    buf[0] = 0;
    cur = buf;

    if (drive != NULL && drive[0] != 0) {
        Path_CopyStr(cur, drive);
        while (*cur != 0) {
            cur++;
        }
        if (cur != out && cur[-1] != ':') {
            *cur = ':';
            cur++;
        }
    }

    if (dir != NULL && dir[0] != 0) {
        Path_CopyStr(cur, dir);
        while (cur[1] != 0) {
            cur++;
        }
        last = *cur;
        if (last != '/' && last != '\\') {
            cur[1] = '\\';
            cur[2] = 0;
            cur++;
        }
        cur++;
    }

    if (fname != NULL) {
        Path_CopyStr(cur, fname);
        if (ext != NULL) {
            if (ext[0] != '.') {
                len = strlen(cur);
                last = cur[(s32)len - 1];
                if (last != '.') {
                    strcat(cur, g_strNullTexture + 0x698);
                }
            }
            strcat(cur, ext);
        }
    }

    Path_CopyStr(out, buf);
}
