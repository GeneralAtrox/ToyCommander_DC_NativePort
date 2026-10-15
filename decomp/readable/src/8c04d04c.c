#include "game.h"

/* Writes through the low-level file back end. Returns 0 when the HQR stream or
 * GDROM back end is in use, since writes are not supported there. */
s32 File_Write(FileHandle file, const void *buf, u32 size)
{
    if (g_fileFromHqr != 0) {
        return 0;
    }
    if (g_fsUseGdrom != 0) {
        return 0;
    }
    return Lib_LowWrite(file, buf, (s32)size);
}
