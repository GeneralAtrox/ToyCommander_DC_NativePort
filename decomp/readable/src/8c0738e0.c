#include "game.h"

/* Resets the colour depth list to its single "ALL" entry (bits 0). */
void Lib_ColorDepthListReset(void)
{
    LibColorDepth *allDepth = g_libColorDepths;
    s32 i;

    for (i = 0; i < 4; i++) {
        allDepth->name[i] = g_strColorDepthAll[i];
    }
    allDepth->bits = 0;
    g_libColorDepthCount = 1;
}
