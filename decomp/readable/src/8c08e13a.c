#include "game.h"

/* Takes the first free movie sound source (0x54 bytes each, in the pool stored after g_movieFrameLag), fills it
 * from the stream header and feeds it the first data. Returns the source, or NULL when the header is missing or
 * empty or no source is free. */
void *Sdk_MovieSndSourceCreate(u32 arg0, s32 arg1, u32 arg2)
{
    const u8 *header = (const u8 *)(uintptr_t)arg0;
    u8 *pool = (u8 *)&g_movieFrameLag;
    u8 *source = *(u8 **)(pool + 0xe1c);
    s32 count;
    s32 index;

    if (header == NULL) {
        return NULL;
    }
    if (*(const u16 *)(header + 2) == 0) {
        return NULL;
    }

    count = *(s32 *)(pool + 0xe24);
    for (index = 0; index < count; index++) {
        if (*(u32 *)(source + 0x18) == 0) {
            break;
        }
        source += 0x54;
    }
    if (index >= count) {
        return NULL;
    }

    *(u32 *)(source + 0x18) = *(const u16 *)(header + 2);
    *(u32 *)(source + 0x20) = *(const u16 *)(header + 0x12);
    /* a copy of the 0x14-byte header */
    *(u16 *)(source + 0x40) = *(const u16 *)(header + 0x00);
    *(u16 *)(source + 0x42) = *(const u16 *)(header + 0x02);
    *(u32 *)(source + 0x44) = *(const u32 *)(header + 0x04);
    *(u32 *)(source + 0x48) = *(const u32 *)(header + 0x08);
    *(u16 *)(source + 0x4c) = *(const u16 *)(header + 0x0c);
    *(u16 *)(source + 0x4e) = *(const u16 *)(header + 0x0e);
    *(u16 *)(source + 0x50) = *(const u16 *)(header + 0x10);
    *(u16 *)(source + 0x52) = *(const u16 *)(header + 0x12);

    Sdk_MovieSndSourceFeed(source, (void *)(uintptr_t)(u32)arg1, arg2);
    return source;
}
