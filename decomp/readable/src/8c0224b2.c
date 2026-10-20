#include "game.h"

/* Sets the current world's target and clears its target position. */
void World_SetTarget(u32 target)
{
    GameWorld *world = g_world;

    world->target = target;
    world->target_pos = NULL;
}
