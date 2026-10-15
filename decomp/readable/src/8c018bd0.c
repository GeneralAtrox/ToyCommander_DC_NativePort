#include "game.h"

/* Returns the transform of a locator. Ids are 1-based; the locator table is an array of Transform,
 * and its base address is stored at GameWorld + 0x148 (no named field in game.h). */
Transform *World_GetLocator(s32 locator_id)
{
    GameWorld *world = g_world;
    u32 table = *(u32 *)((u8 *)world + 0x148);
    u32 index = (u32)locator_id - 1u;

    return (Transform *)(uintptr_t)(table + index * sizeof(Transform));
}
