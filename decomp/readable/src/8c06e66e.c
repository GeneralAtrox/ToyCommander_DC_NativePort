#include "game.h"

/* Moves the read position of a stream: whence 0 = from the start, 2 = from the end, otherwise from the current
 * position. The position is clamped to the data and the new offset from the start is returned (-1 for no stream). */
s32 Lib_StreamSeek(LibStream *stream, s32 offset, s32 whence)
{
    u32 start;
    u32 end;
    u32 cur;

    if (stream == NULL) {
        return -1;
    }

    start = (u32)(uintptr_t)stream->data;
    end = start + stream->size;
    cur = (u32)(uintptr_t)stream->cur;
    if (whence == 0) {
        cur = start;
    } else if (whence == 2) {
        cur = end;
    }

    cur = cur + (u32)offset;
    if (cur > end) {
        cur = end;
    }
    if (cur < start) {
        cur = start;
    }

    stream->cur = (u8 *)(uintptr_t)cur;
    return (s32)(cur - start);
}
