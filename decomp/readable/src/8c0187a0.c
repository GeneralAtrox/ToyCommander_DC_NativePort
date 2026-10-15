#include "game.h"

/* Zeroes two words in each 0x60-byte entry of pool C, and clears the pool counters in the world.
 * The pool's base address is saved at world +0x120. */
void World_ResetPoolC(void)
{
    GameWorld *world;
    u8 *entry;
    s32 count;

    world = g_world;
    *(u32 *)((u8 *)world + 0x128) = 0;
    *(u32 *)((u8 *)world + 0x11c) = 0;
    *(u32 *)((u8 *)world + 0x120) = *(u32 *)((u8 *)world + 0x118);

    entry = (u8 *)(uintptr_t)*(u32 *)((u8 *)world + 0x118);
    count = *(s32 *)((u8 *)world + 0x124);
    for (; count > 0; count--) {
        *(u32 *)entry = 0;
        *(u32 *)(entry + 0x5c) = 0;
        entry += 0x60;
    }
}
