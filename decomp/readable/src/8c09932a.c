#include "game.h"

/* Returns the movie reader's current state word (offset 0x10). */
u32 Sdk_MovieReaderGetState(void *reader)
{
    return *(u32 *)((u8 *)reader + 0x10);
}
