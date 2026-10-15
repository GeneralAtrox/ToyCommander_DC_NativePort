#include "game.h"

/* Takes size zeroed bytes from the end of the current world's buffer e4 and advances its cursor. */
void *World_Alloc(u32 size)
{
    GameWorld *world = g_world;
    u8 *block = world->mem.buffer_e4_cur;

    Mem_Zero(block, size);
    world->mem.buffer_e4_cur = block + size;
    return block;
}
