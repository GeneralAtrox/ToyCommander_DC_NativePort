#include "game.h"

/* Frees a movie reader's buffer, then the reader itself; when the movie system
 * is active (its context has word 0x08 set) the reader is cleared instead. */
void Sdk_MovieReaderDestroy(void *reader)
{
    u32 *movie;

    Mem_Free(*(void **)((u8 *)reader + 0x08));

    /* the word at 0x8c0b023c, just past g_libGripIconPvr: the movie context */
    movie = *(u32 **)(g_libGripIconPvr + 0x288);
    if (movie != NULL && movie[2] != 0) {
        fn_8c08ed9a((u32)(uintptr_t)reader, 0, 0x1b0);
        return;
    }
    Mem_Free(reader);
}
