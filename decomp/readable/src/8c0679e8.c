#include "game.h"

/* Free bytes on drive's memory card: free blocks times block size. The block counts are u16 words in
 * BuDiskInfo.unknown_22, which has no named fields yet: free blocks at info + 0x26, block size at info + 0x2c. */
s32 Vmu_GetFreeBytes(s32 drive)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    u8 *info = (u8 *)&vmu->info;
    u32 freeBlocks = *(u16 *)(info + 0x26);
    u32 blockSize = *(u16 *)(info + 0x2c);

    return (s32)(freeBlocks * blockSize);
}
