#include "game.h"

/* Reads up to size bytes from file into buf and returns the byte count read.
 * HQR files and GDROM files are read in one request; host files are read in
 * FILE_HOST_CHUNK pieces. */
s32 File_Read(FileHandle file, void *buf, u32 size)
{
    s32 total = 0;
    u8 *cursor = (u8 *)buf;
    u32 remaining = size;

    if (g_fileFromHqr != 0) {
        return (s32)HqrFs_Read(file, buf, size);
    }
    if (g_fsUseGdrom != 0) {
        return Fs_Read(file, buf, (s32)size);
    }

    while (remaining > FILE_HOST_CHUNK) {
        total += Lib_LowRead(file, cursor, FILE_HOST_CHUNK);
        remaining -= FILE_HOST_CHUNK;
        cursor += FILE_HOST_CHUNK;
    }
    if (remaining != 0) {
        total += Lib_LowRead(file, cursor, (s32)remaining);
    }
    return total;
}
