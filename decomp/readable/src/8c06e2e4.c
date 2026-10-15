#include "game.h"

/* Copies up to size bytes from the read position of a stream into buf and advances the position.
 * Returns the number of bytes copied (0 at the end of the data). */
u32 Lib_StreamRead(LibStream *stream, void *buf, u32 size)
{
    u32 offset;
    u32 remaining;
    u32 count;

    if (stream == 0) {
        return 0;
    }

    offset = (u32)(stream->cur - stream->data);
    remaining = stream->size - offset;
    if (remaining == 0) {
        return 0;
    }

    if (remaining >= size) {
        count = size;
    } else {
        count = remaining;
    }

    Mem_Copy(buf, stream->cur, count);
    stream->cur += count;

    /* Keep the read position inside the data. */
    if (stream->cur > stream->data + stream->size) {
        stream->cur = stream->data + stream->size;
    }

    return count;
}
