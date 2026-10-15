#include "game.h"

/* Moves the read position of an open file. The handle is an HqrStream pointer here,
   so the seek is handled by Lib_StreamSeek and its result is returned as is. */
s32 HqrFs_Seek(FileHandle file, s32 offset, s32 whence)
{
    LibStream *stream = (LibStream *)(uintptr_t)(u32)file;

    return Lib_StreamSeek(stream, offset, whence);
}
