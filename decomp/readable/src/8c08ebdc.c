#include "game.h"

/* Links an owner and an object to each other (either may be given; the other is found from it): owner word 0xc0
 * points to the object, object word 0x00 back to the owner. Initialises the object when its word 0x44 is clear,
 * then, unless owner word 0xc4 is set, processes entries until there are none left or one is handled. */
void Gd_FileAttachReader(s32 file, u32 reader)
{
    u8 *owner = (u8 *)(uintptr_t)(u32)file;
    u8 *link = (u8 *)(uintptr_t)reader;
    u32 data;
    u32 entry = 0u; /* Lib_MovieReadChunk does not always set it */
    s32 handle;

    data = link != NULL ? *(u32 *)(link + 0x08) : 0u;
    if (owner == NULL) {
        if (link == NULL) {
            return;
        }
        owner = *(u8 **)link;
    } else if (link == NULL) {
        link = *(u8 **)(owner + 0xc0);
    }
    if (link == NULL || owner == NULL) {
        return;
    }

    *(u8 **)(owner + 0xc0) = link;
    *(u8 **)link = owner;
    if (*(u32 *)(link + 0x44) == 0u) {
        Lib_MovieLoadCueTable((void *)link, (void *)(uintptr_t)data, *(u32 *)(owner + 0xc8));
    }
    if (*(u32 *)(owner + 0xc4) != 0u) {
        return;
    }

    for (;;) {
        handle = Lib_MovieReadChunk((void *)(uintptr_t)((s32)(uintptr_t)owner), (void *)&entry, (void *)(uintptr_t)data, 0x4000);
        if (handle == 0) {
            return;
        }
        if (Lib_MovieParseChunk((void *)(uintptr_t)((s32)(uintptr_t)owner), entry, (void *)(uintptr_t)((s32)data), handle) != 0u) {
            return;
        }
    }
}
