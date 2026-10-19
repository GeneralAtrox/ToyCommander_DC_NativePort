#include "game.h"

/* Marks a movie chunk (12-byte entries in the reader's chunk table) as released by setting bit 1 of its
 * flags byte. A negative chunk index means no chunk. */
void Sdk_MovieReaderReleaseChunk(void *reader, s32 chunk)
{
    u8 *chunks;

    if (chunk < 0) {
        return;
    }
    chunks = *(u8 **)((u8 *)reader + 0x38);
    chunks[chunk * 12 + 9] |= 2;
}
