#include "game.h"

/* Bytes of one movie reader record. */
enum { MOVIE_READER_SIZE = 0x1b0 };

/* The reader pool the word after g_libGripIconPvr points to (word 2: readers, word 5: count). */
static u32 *MovieReader_Pool(void)
{
    return (u32 *)(uintptr_t)*(u32 *)(g_libGripIconPvr + 0x288);
}

/* Takes a free reader from the pool (or allocates one when there is no pool) and gives it a
 * buffer of buffer_bytes bytes. Returns NULL when no reader or buffer is available. */
void *Sdk_MovieReaderCreate(u32 buffer_bytes, s32 flags)
{
    u32 *pool = MovieReader_Pool();
    u8 *reader;
    u32 *words;
    void *buffer;

    if (pool != NULL && pool[2] != 0u) {
        s32 count = (s32)pool[5];
        s32 i;

        reader = (u8 *)(uintptr_t)pool[2];
        for (i = 0; i < count; i++) {
            /* word 3 (the buffer size) is 0 for a free reader */
            if (*(u32 *)(reader + 0xc) == 0u) {
                break;
            }
            reader += MOVIE_READER_SIZE;
        }
        if (i >= count) {
            return NULL;
        }
    } else {
        reader = (u8 *)Mem_Calloc(1, MOVIE_READER_SIZE, 0u);
        if (reader == NULL) {
            return NULL;
        }
    }

    words = (u32 *)reader;
    buffer = Mem_Alloc(buffer_bytes);
    words[2] = (u32)(uintptr_t)buffer;
    if (buffer != NULL) {
        words[14] = (u32)(uintptr_t)buffer;
        words[15] = (u32)flags;
        words[8] = 0x810u;
        words[9] = 0x810u;
        words[3] = buffer_bytes;
        return reader;
    }

    /* only a reader of our own allocation is freed; a pool reader stays in the pool */
    pool = MovieReader_Pool();
    if (pool == NULL || pool[2] == 0u) {
        Mem_Free(reader);
    }
    return NULL;
}
