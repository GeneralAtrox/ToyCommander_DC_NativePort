#include "game.h"

/* Makes the shared world the current one, then frees its heap, grid, buffers and the GHQ data it uses. */
u32 World_FreeShared(void)
{
    g_world = &g_sharedWorld;
    g_slotPool = &g_sharedWorld.slot_pool;

    World_FreeHeap();
    World_FreeGrid();
    World_FreeBufferD8();
    World_FreeBufferE4();
    Ghq_FreeSysTextures();
    Ghq_FreeScene();

    return 1;
}
