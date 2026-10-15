#include "game.h"

/* Reads up to size bytes from an open file into buf. The HqrStream handle is the
 * LibStream record, so the read is forwarded to Lib_StreamRead and its result is
 * returned as is. */
u32 HqrFs_Read(FileHandle file, void *buf, u32 size)
{
    LibStream *stream = (LibStream *)(uintptr_t)file;

    return Lib_StreamRead(stream, buf, size);
}
