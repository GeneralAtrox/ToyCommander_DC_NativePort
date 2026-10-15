#include "game.h"

/* Allocates the world's E4 buffer and records its address at +0xe8 too. Returns size, or 0 if the
 * allocation failed. The world pointer is reloaded after the call, as the original does. */
u32 World_InitBufferE4(u32 size)
{
    GameWorld *world = g_world;

    *(u32 *)((u8 *)world + 0xe4) = (u32)(uintptr_t)Mem_AllocAligned(size);

    world = g_world;
    *(u32 *)((u8 *)world + 0xe8) = *(u32 *)((u8 *)world + 0xe4);

    world = g_world;
    if (*(u32 *)((u8 *)world + 0xe4) == 0) {
        return 0;
    }
    return size;
}
