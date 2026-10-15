#include "game.h"

/* Seeks to a byte offset: whole sectors go to gdFs, the remainder becomes the position in the read buffer. */
s32 Fs_Seek(FileHandle file, s32 offset, s32 whence)
{
    const s32 sectorBytes = 2048;
    GDFS gdfs = (GDFS)(uintptr_t)file;
    s32 sectors;
    s32 position;

    sectors = offset / sectorBytes;
    if (sectors != 0) {
        if (gdFsSeek(gdfs, sectors, whence) != 0) {
            return 0;
        }
        if (gdFsRead(gdfs, 1, g_fsReadBuf) != 0) {
            return 0;
        }
    }

    g_fsBufPos = offset - sectors * sectorBytes;
    if (offset < 0) {
        g_fsBufPos += sectorBytes - 1;
    }

    position = gdFsTell(gdfs);
    return (s32)((u32)position * (u32)sectorBytes + (u32)g_fsBufPos);
}
