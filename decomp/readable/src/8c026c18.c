#include "game.h"

/* Resets the global script variables of the current world to their scene start values: the offsets table
 * entry at var_count is the start of the initial values. */
void Scene_ResetVars(void)
{
    GameWorld *world = g_world;
    u32 *initial_values = world->var_offsets + world->var_count;

    Mem_Copy(world->global_vars, initial_values, world->vars_size);
}
