#include "game.h"

/* Bytecode of a script of the current world. Script ids are 1-based. */
const u8 *World_GetScript(s32 script_id)
{
    GameWorld *world = g_world;

    return (const u8 *)world->scripts[script_id - 1];
}
