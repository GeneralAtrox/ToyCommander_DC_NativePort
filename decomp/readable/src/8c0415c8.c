#include "game.h"

/* Loads the system texture pack entry into the resource buffer and records where its data
 * and the free space after it begin. Does nothing if the entry cannot be loaded. */
void Ghq_LoadSysTexturePack(void)
{
    s32 loaded;
    u8 *bufEnd;

    loaded = Ghq_LoadEntryRaw(&g_ghqFile, 9, g_resBufCur);
    if (loaded == 0) {
        return;
    }

    Mem_Copy(&g_sysTexPackHeader, &g_ghqEntry, sizeof(HqrEntryHeader));
    g_sysTexPackData = g_resBufCur;
    bufEnd = g_resBufCur + (u32)loaded;
    g_sysTexPackEnd = bufEnd;
    g_resBufCur = bufEnd;
}
