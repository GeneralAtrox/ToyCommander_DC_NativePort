#include "game.h"

/* Unloads the item of the unit that the player's viewport is following. */
void Player_UnloadItem(s32 index)
{
    Viewport *viewport = &g_viewports[index];
    Entity *carrier = viewport->followed;

    Unit_UnloadItem(carrier);
}
