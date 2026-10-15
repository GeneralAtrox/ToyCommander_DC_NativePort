#include "game.h"

/* Reads entry index of an HQR file into dst (a block of the resource buffer). Returns the result of
 * Hqr_ReadEntryData, or 0 when the entry header cannot be read. The size checks only report errors. */
s32 Ghq_LoadEntry(HqrFile *hqr, s32 index, void *dst)
{
    u8 *buf_start;
    u8 *buf_end;
    u32 dst_end;
    u32 read_size;

    if (Hqr_ReadEntryHeader(hqr, index, &g_ghqEntry) == 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x227, g_strErrLoadGhqHeader, index);
        return 0;
    }

    buf_start = g_resBuf;
    buf_end = g_resBufEnd;
    dst_end = (u32)(uintptr_t)dst + g_ghqEntry.size;
    if (dst_end >= (u32)(uintptr_t)buf_end) {
        Debug_Fatalf(g_strRessGhqSource, 0x21b, g_strErrResBufTooSmall,
                     (s32)(dst_end - (u32)(uintptr_t)buf_start));
    }

    read_size = Hqr_ReadEntryData(hqr, &g_ghqEntry, dst);
    if (read_size == 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x221, g_strErrReadGhqIndex, index);
    }
    return (s32)read_size;
}
