#include "game.h"

/* Loads GHQ entry index into the resource buffer. Without a fixup the entry is returned as it is. With one, the
 * entry is a table: a count, then count byte offsets. Each offset is turned into a pointer and passed to fixup. */
static void *LoadGhqEntry(s32 index, GhqFixupFn fixup)
{
    u32 size;
    u8 *block;
    u32 *table;
    s32 count;
    s32 i;

    size = Hqr_ReadEntryHeader(&g_ghqFile, index, &g_ghqEntry);
    if ((s32)size <= 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x278, g_strErrLoadGhqHeader, index);
        return NULL;
    }

    block = ResBuf_Alloc(size);
    if (block == NULL) {
        u8 *buf_start = g_resBuf;

        Debug_Fatalf(g_strRessGhqSource, 0x273, g_strResBufGhqIndex, index,
                     (s32)(g_resBufEnd - buf_start),
                     (s32)(g_resBufCur - buf_start) + (s32)size);
        return NULL;
    }

    if (Hqr_ReadEntryData(&g_ghqFile, &g_ghqEntry, block) == 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x26e, g_strErrReadGhqIndex, index);
        return block;
    }

    if (fixup == NULL) {
        return block;
    }

    table = (u32 *)block;
    count = (s32)table[0];
    for (i = 0; i < count; i++) {
        u8 *item = block + table[1 + i];

        table[1 + i] = (u32)(uintptr_t)item;
        fixup(item);
    }
    return (void *)(table + 1);
}

/* Loads GHQ entry index (see LoadGhqEntry). fixup is also what the r8 register holds while it runs. */
void *Ghq_LoadTable(s32 index, GhqFixupFn fixup)
{
    u32 saved_r8 = sh4_r(8);
    void *table;

    sh4_set_r(8, (u32)(uintptr_t)fixup);
    table = LoadGhqEntry(index, fixup);
    sh4_set_r(8, saved_r8);
    return table;
}
