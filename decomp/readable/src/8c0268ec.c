#include "game.h"

/* Address of the global variable at byte offset `offset` in the world's variable block.
 * GameWorld has no named field for the block pointer yet: it is at 0x16c (inside unknown_000). */
u8 *World_GetGlobalVar(s32 offset)
{
    GameWorld *world = g_world;
    u8 *vars = *(u8 **)((u8 *)world + 0x16c);

    return vars + offset;
}
