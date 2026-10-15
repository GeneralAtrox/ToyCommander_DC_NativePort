#include "game.h"

/* Reads entry `index` of hqr into dst. Its header goes to g_ghqEntry; the entry is checked against the free end of
 * the resource buffer first. Problems are reported through Debug_Fatalf, and the read is still attempted. */
s32 Ghq_LoadEntryRaw(HqrFile *hqr, s32 index, void *dst)
{
    HqrEntryHeader *header = &g_ghqEntry;
    u32 dst_addr = (u32)(uintptr_t)dst;
    u32 dst_end;
    s32 result;

    if (Hqr_ReadEntryHeader(hqr, index, header) == 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x20a, g_strErrLoadGhqHeader, index, (u32)(uintptr_t)hqr);
        return 0;
    }

    dst_end = dst_addr + header->size;
    if (dst_end >= (u32)(uintptr_t)g_resBufEnd) {
        Debug_Fatalf(g_strRessGhqSource, 0x1ff, g_strErrResBufTooSmall,
                     dst_end - (u32)(uintptr_t)g_resBuf, (u32)(uintptr_t)hqr);
    }

    result = Hqr_ReadEntryRaw(hqr, header, dst);
    if (result == 0) {
        Debug_Fatalf(g_strRessGhqSource, 0x205, g_strErrReadGhqIndex, index, (u32)(uintptr_t)hqr);
    }
    return result;
}
