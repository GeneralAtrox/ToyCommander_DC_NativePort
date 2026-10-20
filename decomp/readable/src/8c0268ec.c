#include "game.h"

/* Address of a script global variable: offset is a byte offset into the current world's global variables. */
u8 *World_GetGlobalVar(s32 offset)
{
    GameWorld *world = g_world;
    u8 *globals = world->global_vars;

    return globals + offset;
}
