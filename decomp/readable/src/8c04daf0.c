#include "game.h"

/* Reads `size` bytes of `file` into `buf`. A request of a sector or more reads its whole sectors straight into buf
 * (a failed read returns 0). A smaller one is read through g_fsReadBuf and copied out. */
u32 Fs_RequestRead(FileHandle file, void *buf, u32 size)
{
    GDFS gdfs = (GDFS)(uintptr_t)file;
    u32 sectors;
    s32 status;

    if (size == 0) {
        return 0;
    }

    if (size >= FS_SECTOR_SIZE) {
        sectors = size / FS_SECTOR_SIZE;
        if (gdFsReqRd32(gdfs, (s32)sectors, buf) != 0) {
            return 0;
        }
        return sectors * FS_SECTOR_SIZE;
    }

    if (gdFsRead(gdfs, 1, g_fsReadBuf) != 0) {
        return size;
    }

    do {
        status = gdFsGetStat(gdfs);
    } while (status == 1);

    Mem_Copy(buf, g_fsReadBuf, size);
    g_fsBufPos = FS_SECTOR_SIZE;
    return size;
}
