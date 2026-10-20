#include "game.h"

/* Aims the current world's target position at a locator's position. Id 0 means none and does nothing. */
void World_SetTargetLocator(s32 locator_id)
{
    Transform *locator;
    GameWorld *world;

    if (locator_id == 0) {
        return;
    }
    locator = World_GetLocator(locator_id);
    world = g_world;
    world->target_pos = &locator->pos;
}
