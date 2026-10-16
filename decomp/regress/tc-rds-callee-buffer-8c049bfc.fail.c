#include "game.h"

/* Control: the second scan reads the entry after the one it counts. */
s32 fn_8c049bfc(void)
{
    u32 toc[102];
    s32 index = 2;
    s32 count;

    while (Gd_GetToc(1, toc) == -13) {
    }
    while ((toc[index] >> 24) != 1u) {
        index++;
    }
    g_cddaTrackBase = 4;
    while ((toc[index + 1] >> 24) == 1u) {
        index++;
    }
    count = index - g_cddaTrackBase;
    g_cddaTrackCount = count;
    return count;
}
