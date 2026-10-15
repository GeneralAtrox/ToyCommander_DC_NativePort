#include "game.h"

/* Stores the new target in the world, then clears the word at 0x7c. GameWorld has no named fields there yet. */
void World_SetTarget(u32 target)
{
    GameWorld *world = g_world;

    *(u32 *)((u8 *)world + 0x74) = target;
    *(u32 *)((u8 *)world + 0x7c) = 0;
}
