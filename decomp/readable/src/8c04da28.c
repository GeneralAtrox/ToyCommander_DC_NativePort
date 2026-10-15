#include "game.h"

/* Reads up to size bytes of a file into buf and returns the count read. Bytes left in the sector buffer (from
 * g_fsBufPos) come first, then whole sectors are read straight into buf, then one more sector is read into the
 * buffer and its first bytes are copied for the tail; g_fsBufPos is left at the tail length. */
s32 Fs_Read(FileHandle file, void *buf, s32 size)
{
    u8 *dst = (u8 *)buf;
    u8 *sector = (u8 *)g_fsReadBuf;
    GDFS handle = (GDFS)(uintptr_t)file;
    s32 remaining = size;
    s32 sectors;
    s32 status;

    while (remaining > 0 && g_fsBufPos < FS_SECTOR_SIZE) {
        *dst = sector[g_fsBufPos];
        g_fsBufPos++;
        dst++;
        remaining--;
    }

    if (remaining >= FS_SECTOR_SIZE) {
        sectors = Shc_DivS32(FS_SECTOR_SIZE, remaining);
        if (gdFsRead(handle, sectors, dst) != 0) {
            return size - remaining;
        }
        do {
            status = gdFsGetStat(handle);
        } while (status == 1);
        remaining -= sectors * FS_SECTOR_SIZE;
        dst += sectors * FS_SECTOR_SIZE;
    }

    if (remaining > 0) {
        if (gdFsRead(handle, 1, g_fsReadBuf) != 0) {
            return size - remaining;
        }
        do {
            status = gdFsGetStat(handle);
        } while (status == 1);
        Mem_Copy(dst, g_fsReadBuf, (u32)remaining);
        g_fsBufPos = remaining;
        return size;
    }

    return size - remaining;
}
