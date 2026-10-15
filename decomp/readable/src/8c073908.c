#include "game.h"

/* Adds a colour depth to g_libColorDepths unless it is already listed (entry 0 is "ALL" and is skipped).
 * The new entry is named by Text_FormatInt(bits). */
void Lib_ColorDepthListAdd(s32 bits)
{
    s32 count;
    s32 i;
    char *text;
    LibColorDepth *entry;

    count = g_libColorDepthCount;
    if (count >= LIB_COLOR_DEPTH_MAX) {
        return;
    }

    for (i = 1; i < count; i++) {
        if (g_libColorDepths[i].bits == bits) {
            return;
        }
    }

    text = Text_FormatInt(bits);

    entry = &g_libColorDepths[g_libColorDepthCount];
    Shc_StrCpyUnaligned(entry->name, text, (u32)bits);

    entry = &g_libColorDepths[g_libColorDepthCount];
    entry->bits = bits;

    g_libColorDepthCount = g_libColorDepthCount + 1;
}
