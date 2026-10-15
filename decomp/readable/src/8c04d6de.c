#include "game.h"

/* Makes path absolute. A path starting with '\' is taken from the drive root; any other path is appended
 * to g_fsCurDir. The result is built in g_pathResult, then its "." and ".." parts are resolved in place. */
void Path_MakeAbsolute(char *path)
{
    char *result = g_pathResult;
    char *dot;
    char *rest;
    u32 len;
    s32 last;

    if (path[0] == '\\') {
        result[0] = 0;
    } else {
        len = strlen(g_fsCurDir);
        last = (s32)len - 1;
        Shc_StrCpyUnaligned(result, g_fsCurDir, (u32)last);
        if (result[last] != '\\' && result[last] != '/') {
            result[last + 1] = '\\';
            result[last + 2] = 0;
        }
    }

    len = strlen(path);
    last = (s32)len - 1;
    if (last > 0 && (path[last] == '\\' || path[last] == '/')) {
        path[last] = 0;
    }
    strcat(result, path);

    dot = strchr(result, '.');
    while (dot != NULL) {
        rest = dot;
        while (*rest == '.' || *rest == '\\' || *rest == '/') {
            rest++;
        }

        *dot = 0;
        if (dot[1] == '.') {
            dot--;
            if (*dot == '\\' || *dot == '/') {
                dot--;
            }
            while (dot > result) {
                if (*dot == '\\' || *dot == '/') {
                    break;
                }
                dot--;
            }
            if (dot == result) {
                dot++;
            }
        }

        if (*rest == 0) {
            *dot = 0;
        } else {
            len = strlen(rest);
            memmove(dot, rest, len);
        }
        dot = strchr(result, '.');
    }
}
