#include "game.h"

/* Returns the transform of a locator (1-based id) in the current world. */
Transform *World_GetLocator(s32 locator_id)
{
    GameWorld *world = g_world;

    return &world->locators[locator_id - 1];
}
