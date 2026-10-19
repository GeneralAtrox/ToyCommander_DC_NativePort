#include "game.h"

/* Releases a movie sound ring: clears its in-use word (offset 0x18). A NULL ring is ignored. */
void Sdk_MovieSndRingFree(void *ring)
{
    if (ring == 0) {
        return;
    }
    *(u32 *)((u8 *)ring + 0x18) = 0;
}
