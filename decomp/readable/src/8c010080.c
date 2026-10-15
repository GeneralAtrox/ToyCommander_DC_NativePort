#include "game.h"

/* Points g_world and g_slotPool at g_sharedWorld, clears it, then creates its heap, buffers, slot pool and
 * events. Returns the sum of the step results, or 0 as soon as one step returns 0. */
s32 World_InitShared(void)
{
    GameWorld *world = &g_sharedWorld;
    u32 total = 0;
    u32 part;

    g_world = world;
    g_slotPool = WORLD_SLOT_POOL(world);
    Mem_Zero(world, WORLD_SIZE);

    part = World_InitHeap(0x5000);
    if (part == 0) {
        return 0;
    }
    total += part;

    part = World_InitBufferD8(0x19000);
    if (part == 0) {
        return 0;
    }
    total += part;

    part = SlotPool_Init(0x32);
    if (part == 0) {
        return 0;
    }
    total += part;

    part = World_InitEvents(0x19);
    if (part == 0) {
        return 0;
    }
    total += part;

    part = SceneList_Load();
    if (part == 0) {
        return 0;
    }
    total += part;

    return (s32)total;
}
