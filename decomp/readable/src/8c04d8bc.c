#include "game.h"

/* Copies the current directory into buf (or into g_pathResult when buf is NULL), at most size bytes.
 * A NULL buf gets the shared result buffer, so size is capped to its length. */
char *Fs_GetCurrentDir(char *buf, s32 size)
{
    char *dst = buf;
    s32 count = size;

    if (dst == NULL) {
        dst = g_pathResult;
        if (count >= PATH_MAX_LEN) {
            count = PATH_MAX_LEN;
        }
    }

    strncpy(dst, g_fsCurDir, (u32)count);

    return dst;
}
