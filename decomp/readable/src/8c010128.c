#include "game.h"

/* Points the game at the level world, clears it, and runs each subsystem's init in turn. Returns the sum of the
 * init results, or 0 as soon as one of them fails. */
s32 World_InitLevel(void)
{
    GameWorld *world = &g_levelWorld;
    u32 total = 0;
    u32 result;

    g_world = world;
    g_slotPool = WORLD_SLOT_POOL(world);
    Mem_Zero(world, WORLD_SIZE);

    result = World_InitHeap(0xd4800);
    if (result == 0) return 0;
    total += result;

    result = World_InitGrid(0x1a9000);
    if (result == 0) return 0;
    total += result;

    result = World_InitBufferD8(0x177000);
    if (result == 0) return 0;
    total += result;

    result = World_InitBufferE4(0x57800);
    if (result == 0) return 0;
    total += result;

    result = SlotPool_Init(0x400);
    if (result == 0) return 0;
    total += result;

    result = World_InitPoolA(0x96);
    if (result == 0) return 0;
    total += result;

    result = World_InitObjects(0x32);
    if (result == 0) return 0;
    total += result;

    result = World_InitPoolC(0x28);
    if (result == 0) return 0;
    total += result;

    result = World_InitEvents(0xc8);
    if (result == 0) return 0;
    total += result;

    result = SpriteSys_Init(0x1f4, 0x7d0);
    if (result == 0) return 0;
    total += result;

    return (s32)total;
}
