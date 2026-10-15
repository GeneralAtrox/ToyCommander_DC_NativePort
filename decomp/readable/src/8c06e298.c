#include "game.h"

/* Closes a stream: a write-mode stream is saved back to its file, the data it owns is freed, then the stream. */
void Lib_StreamClose(LibStream *stream)
{
    if (stream == 0) {
        return;
    }

    if (stream->pos_110 != 0) {
        File_Save(stream->name, stream->data, (s32)(stream->cur - stream->data));
    }

    if (stream->flag_10c != 0) {
        Mem_FreeAligned(stream->data);
    }

    Mem_FreeAligned(stream);
}
