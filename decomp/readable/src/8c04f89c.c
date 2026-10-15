#include "game.h"

/* Seeks an open host file; returns whatever Lib_HostSeek returns. */
s32 HostFile_Seek(FileHandle file, s32 offset, s32 whence)
{
    return Lib_HostSeek(file, offset, whence);
}
