#include "game.h"

/* Releases a movie sound source: clears its in-use word. A null source is ignored. */
void Sdk_MovieSndSourceFree(void *source)
{
    if (source == NULL) {
        return;
    }
    *(u32 *)((u8 *)source + 0x18) = 0; /* in_use */
}
