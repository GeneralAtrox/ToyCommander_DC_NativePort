#include "game.h"

/* Allocates the event array (28 bytes per event) for g_world and resets the event lists. Returns the array size,
 * or 0 when the allocation failed. GameWorld has no event fields yet: 0x12c is the array pointer and 0x138 the
 * capacity. */
s32 World_InitEvents(s32 capacity)
{
    u32 size = (u32)capacity * 0x1cu;
    u32 *events_field = (u32 *)((u8 *)g_world + 0x12c);
    GameWorld *world;

    *events_field = (u32)(uintptr_t)Mem_AllocAligned(size);

    world = g_world;
    if (*(u32 *)((u8 *)world + 0x12c) == 0) {
        return 0;
    }

    *(u32 *)((u8 *)world + 0x138) = (u32)capacity;
    World_ResetEvents();
    return (s32)size;
}
