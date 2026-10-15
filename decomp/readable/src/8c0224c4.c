#include "game.h"

/* Makes the world's target the position of a locator. Locator 0 means none, so nothing changes. */
void World_SetTargetLocator(s32 locator_id)
{
    Transform *locator;
    GameWorld *world;

    if (locator_id == 0) {
        return;
    }
    locator = World_GetLocator(locator_id);
    world = g_world;
    *(u32 *)((u8 *)world + 0x7c) = (u32)(uintptr_t)&locator->pos;
}
