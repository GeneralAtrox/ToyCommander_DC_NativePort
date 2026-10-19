#include "game.h"

/* A movie sound ring's channel count (word 0x18 of a 0x20-byte ring); 0 = the ring is free. */
static s32 *ring_channels(u8 *ring)
{
    return (s32 *)(ring + 0x18);
}

/* Claims a free movie sound ring for the given channel count and sets it up; returns it, or NULL if
 * channels is 0 or every ring is in use. The ring pool and its size are stored after g_movieFrameLag. */
void *Sdk_MovieSndRingCreate(u32 arg0, u32 arg1, u32 size, u32 blocks, s32 channels, u32 arg5)
{
    u8 *ring = *(u8 **)((u8 *)&g_movieFrameLag + 0xe20);
    s32 count;
    s32 index;

    if (channels == 0) {
        return 0;
    }

    count = *(s32 *)((u8 *)&g_movieFrameLag + 0xe28);
    for (index = 0; index < count; index++) {
        if (*ring_channels(ring) == 0) {
            break;
        }
        ring += 0x20;
    }
    if (index >= count) {
        return 0;
    }

    *ring_channels(ring) = channels;
    Sdk_MovieSndRingSetup(ring, (void *)(uintptr_t)arg0, (void *)(uintptr_t)arg1, (s32)size, (s32)blocks,
                          channels, (s32)arg5);
    return ring;
}
