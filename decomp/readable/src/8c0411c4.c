#include "game.h"

/* Opens an HQR archive and reads its entry table: the first word of the
 * caller's offsets buffer is the table size in bytes, so the entry count is
 * that size / 4 - 1 (the last slot is the end marker). */
FileHandle Hqr_Open(const char *path, HqrFile *hqr)
{
    u32 count;

    hqr->file = File_Open(path, FILE_MODE_READ);
    if (hqr->file == 0) {
        return hqr->file;
    }

    File_Read(hqr->file, hqr->offsets, 4);

    count = (hqr->offsets[0] >> 2) - 1;
    hqr->count = (s32)count;
    File_Read(hqr->file, hqr->offsets + 1, count << 2);

    return hqr->file;
}
