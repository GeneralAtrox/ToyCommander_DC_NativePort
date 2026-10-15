#include "game.h"

/* Size in bytes of a file on drive's memory card: its block count (Bu_GetFileSize) times the card's block size
 * from the drive's disk info. 0 when the call fails. */
s32 Vmu_GetFileBytes(s32 drive, const char *name)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    s32 blocks;
    u16 blockSize;

    blocks = Bu_GetFileSize(vmu->drive, name);
    if (blocks < 0) {
        return 0;
    }
    /* BuDiskInfo has no named field at +0x2c (VmuDrive +0x44): the block size word. */
    blockSize = *(u16 *)((u8 *)&vmu->info + 0x2c);
    return (s32)((u32)blocks * (u32)blockSize);
}
