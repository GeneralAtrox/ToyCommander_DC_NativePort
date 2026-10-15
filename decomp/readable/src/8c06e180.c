#include "game.h"

/* Opens a whole-file stream. A read stream loads the file; a write stream starts empty with bufferSize bytes
 * (a default when 0). A caller buffer, if given, holds the data instead of a heap block. Returns NULL on failure. */
LibStream *Lib_StreamOpen(const char *name, s32 mode, void *buffer, u32 bufferSize)
{
    u32 fileSize;
    LibStream *stream;
    u32 loadedSize;

    if (mode == LIB_STREAM_WRITE) {
        if (bufferSize == 0u) {
            bufferSize = LIB_STREAM_DEFAULT_WRITE_BYTES;
        }
        fileSize = bufferSize;
    } else {
        fileSize = File_GetSize(name);
        if (fileSize == 0u) {
            return NULL;
        }
        if (bufferSize == 0u) {
            bufferSize = fileSize;
        } else if (bufferSize < fileSize) {
            if (buffer != NULL) {
                return NULL;
            }
            bufferSize = fileSize;
        }
    }

    stream = Mem_AllocAligned(sizeof(LibStream));
    if (stream == NULL) {
        return NULL;
    }
    Shc_StrCpyUnaligned(stream->name, name, sizeof(LibStream));

    if (buffer != NULL) {
        stream->data = (u8 *)buffer;
        stream->flag_10c = 0u;
    } else {
        stream->data = (u8 *)Mem_AllocAligned(bufferSize + 1u);
        if (stream->data == NULL) {
            Mem_FreeAligned(stream);
            return NULL;
        }
        stream->flag_10c = 1u;
    }

    stream->size = bufferSize;
    stream->pos_110 = (u32)mode;
    stream->cur = stream->data;

    if (mode != LIB_STREAM_WRITE) {
        loadedSize = File_Load(name, stream->data);
        if (loadedSize != fileSize) {
            if (stream->flag_10c != 0u) {
                Mem_FreeAligned(stream->data);
            }
            Mem_FreeAligned(stream);
            return NULL;
        }
    }

    return stream;
}
